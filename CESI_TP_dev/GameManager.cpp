#include "GameManager.h"

#include <iomanip>
#include <sstream>
#include <vector>

#include "Display.h"
#include "GameNetwork.h"
#include "GameUtils.h"

namespace
{
    const unsigned short GamePort = 27015;

    std::string BuildStateMessage(const std::string& command, int turn, Player* player1, Player* player2)
    {
        std::ostringstream message;
        message << command << " " << turn << " "
            << std::quoted(player1->GetFighter(0)->GetStatus()) << " "
            << std::quoted(player2->GetFighter(0)->GetStatus());
        return message.str();
    }

    bool ParseAction(const std::string& message, std::string& action)
    {
        std::istringstream input(message);
        std::string command;
        std::string extra;
        if (!(input >> command >> action) || command != "ACTION" || (input >> extra)) return false;
        return action == "Attack" || action == "Special";
    }

    void ExecuteAction(Player* actor, Player* target, const std::string& action)
    {
        if (action == "Attack")
            actor->GetFighter(0)->Attack(target->GetFighter(0));
        else
            actor->GetFighter(0)->Special(target->GetFighter(0));
    }
}

GameManager::GameManager() : mPlayer1(nullptr), mPlayer2(nullptr), mCurrentPlayer(nullptr), mTurn(0)
{
}

void GameManager::init()
{
    mPlayer1 = new Player("Joueur 1");
    mPlayer2 = new Player("Joueur 2");
    mCurrentPlayer = mPlayer1;
}

void GameManager::Run()
{
    Display::ShowTitle();
    Display::ShowFighterPrompt(1);
    mPlayer1->ChooseFighter();

    Display::ShowFighterPrompt(2);
    mPlayer2->ChooseFighter();

    Display::ShowMatchup(mPlayer1->GetName(), mPlayer1->GetFighterName(0), mPlayer2->GetName(), mPlayer2->GetFighterName(0));

    while (mPlayer1->GetFighter(0)->GetHp() > 0 && mPlayer2->GetFighter(0)->GetHp() > 0)
    {
        //system("cls");

        Display::ShowTurn(mTurn + 1);
        PrintStatus();
        for (int actionIndex = 0; actionIndex < 2 &&
            mPlayer1->GetFighter(0)->GetHp() > 0 && mPlayer2->GetFighter(0)->GetHp() > 0;
            actionIndex++)
        {
            mCurrentPlayer = (actionIndex == 0) ? mPlayer1 : mPlayer2;
            Player* otherPlayer = (actionIndex == 0) ? mPlayer2 : mPlayer1;
            std::vector<std::string> actions = { "Attack", "Special" };
            std::string action = Display::AskChoice(mCurrentPlayer->GetName() + ", choisis ton action :", actions);
            if (action == "Attack")
            {
                mCurrentPlayer->GetFighter(0)->Attack(otherPlayer->GetFighter(0));
            }
            else if (action == "Special")
            {
                mCurrentPlayer->GetFighter(0)->Special(otherPlayer->GetFighter(0));
            }
        }
        UpdateEffects();
        mTurn++;
    }

    std::string winner = (mPlayer1->GetFighter(0)->GetHp() > 0) ? mPlayer1->GetName() : mPlayer2->GetName();
    Display::ShowWinner(winner);
}

void GameManager::PrintStatus()
{
    Display::ShowStatus(mPlayer1->GetFighter(0)->GetStatus(), mPlayer2->GetFighter(0)->GetStatus());
}

void GameManager::UpdateEffects()
{
    mPlayer1->GetFighter(0)->UpdateEffects();
    mPlayer2->GetFighter(0)->UpdateEffects();
}

void GameManager::RunHost()
{
    Display::ShowTitle();
    Display::ShowMessage("Serveur en attente d'un joueur sur le port 27015...");
    Display::ShowMessage("Indique a ton ami ton adresse IPv4 locale (ipconfig) et autorise le jeu dans le pare-feu Windows si necessaire.");

    GameNetwork network;
    if (!network.Host(GamePort))
    {
        Display::ShowMessage("Impossible de demarrer le serveur ou d'accepter la connexion.");
        return;
    }
    Display::ShowMessage("Joueur distant connecte.");

    Display::ShowFighterPrompt(1);
    mPlayer1->ChooseFighter();
    if (!network.SendLine("PICK_FIGHTER"))
    {
        Display::ShowMessage("Connexion interrompue.");
        return;
    }

    std::string message;
    if (!network.ReceiveLine(message))
    {
        Display::ShowMessage("Le joueur distant s'est deconnecte.");
        return;
    }

    std::istringstream fighterInput(message);
    std::string command, type, name, extra;
    if (!(fighterInput >> command >> type >> std::quoted(name)) || command != "FIGHTER" ||
        (fighterInput >> extra) || !mPlayer2->SetFighter(type, name))
    {
        network.SendLine("ERROR Invalid fighter selection");
        Display::ShowMessage("Choix du joueur distant invalide.");
        return;
    }

    Display::ShowMatchup(mPlayer1->GetName(), mPlayer1->GetFighterName(0), mPlayer2->GetName(), mPlayer2->GetFighterName(0));
    if (!network.SendLine(BuildStateMessage("STATE", 0, mPlayer1, mPlayer2)))
    {
        Display::ShowMessage("Connexion interrompue.");
        return;
    }

    const std::vector<std::string> actions = { "Attack", "Special" };
    while (mPlayer1->GetFighter(0)->GetHp() > 0 && mPlayer2->GetFighter(0)->GetHp() > 0)
    {
        Display::ShowTurn(mTurn + 1);
        PrintStatus();
        const std::string localAction = Display::AskChoice(mPlayer1->GetName() + ", choisis ton action :", actions);
        ExecuteAction(mPlayer1, mPlayer2, localAction);

        if (mPlayer2->GetFighter(0)->GetHp() > 0)
        {
            if (!network.SendLine(BuildStateMessage("YOUR_TURN", mTurn + 1, mPlayer1, mPlayer2)) ||
                !network.ReceiveLine(message))
            {
                Display::ShowMessage("Le joueur distant s'est deconnecte.");
                return;
            }

            std::string remoteAction;
            if (!ParseAction(message, remoteAction))
            {
                network.SendLine("ERROR Invalid action");
                Display::ShowMessage("Action distante invalide.");
                return;
            }
            ExecuteAction(mPlayer2, mPlayer1, remoteAction);
        }

        UpdateEffects();
        ++mTurn;
        if (!network.SendLine(BuildStateMessage("STATE", mTurn, mPlayer1, mPlayer2)))
        {
            Display::ShowMessage("Connexion interrompue.");
            return;
        }
    }

    const std::string winner = (mPlayer1->GetFighter(0)->GetHp() > 0) ? mPlayer1->GetName() : mPlayer2->GetName();
    std::ostringstream result;
    result << "WINNER " << std::quoted(winner);
    network.SendLine(result.str());
    Display::ShowWinner(winner);
}

void GameManager::RunClient(const std::string& serverAddress)
{
    Display::ShowTitle();
    GameNetwork network;
    if (!network.Connect(serverAddress, GamePort))
    {
        Display::ShowMessage("Impossible de se connecter au serveur. Verifie l'adresse IP et le pare-feu.");
        return;
    }

    std::string message;
    if (!network.ReceiveLine(message) || message != "PICK_FIGHTER")
    {
        Display::ShowMessage("Le serveur a ferme la connexion ou a envoye une requete invalide.");
        return;
    }

    Display::ShowFighterPrompt(2);
    Player remotePlayer("Joueur 2");
    remotePlayer.ChooseFighter();
    const int elementIndex = static_cast<int>(remotePlayer.GetFighter(0)->GetElement());
    const std::vector<std::string> types = GetElementTypeNames();
    if (elementIndex < 0 || elementIndex >= static_cast<int>(types.size()))
    {
        Display::ShowMessage("Type de combattant invalide.");
        return;
    }

    std::ostringstream fighterMessage;
    fighterMessage << "FIGHTER " << types[elementIndex] << " " << std::quoted(remotePlayer.GetFighterName(0));
    if (!network.SendLine(fighterMessage.str()))
    {
        Display::ShowMessage("Connexion interrompue.");
        return;
    }

    while (network.ReceiveLine(message))
    {
        std::istringstream input(message);
        std::string command;
        if (!(input >> command)) continue;
        if (command == "WINNER")
        {
            std::string winner;
            if (input >> std::quoted(winner)) Display::ShowWinner(winner);
            return;
        }
        if (command == "ERROR")
        {
            Display::ShowMessage("Le serveur a refuse une requete.");
            return;
        }

        int turn = 0;
        std::string status1, status2;
        if ((command != "STATE" && command != "YOUR_TURN") ||
            !(input >> turn >> std::quoted(status1) >> std::quoted(status2)))
        {
            Display::ShowMessage("Message serveur invalide.");
            return;
        }
        if (command == "STATE")
        {
            Display::ShowStatus(status1, status2);
            continue;
        }

        Display::ShowTurn(turn);
        Display::ShowStatus(status1, status2);
        const std::vector<std::string> actions = { "Attack", "Special" };
        const std::string action = Display::AskChoice("Joueur 2, choisis ton action :", actions);
        if (!network.SendLine("ACTION " + action))
        {
            Display::ShowMessage("Connexion interrompue.");
            return;
        }
    }
    Display::ShowMessage("Connexion au serveur perdue.");
}