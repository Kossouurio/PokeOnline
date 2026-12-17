#include "Display.h"

#include <cctype>
#include <iostream>

namespace
{
    bool IsInteger(const std::string& value)
    {
        if (value.empty()) return false;
        for (char character : value)
        {
            if (!std::isdigit(static_cast<unsigned char>(character))) return false;
        }
        return true;
    }
}

void Display::ShowMessage(const std::string& message)
{
    std::cout << message << std::endl;
}

std::string Display::AskString(const std::string& question)
{
    std::cout << question << "\n";
    std::string answer;
    std::cin >> answer;
    return answer;
}

std::string Display::AskChoice(const std::string& question, const std::vector<std::string>& answers)
{
    std::cout << question << "\n";
    for (std::size_t i = 0; i < answers.size(); i++)
    {
        std::cout << i + 1 << ") " << answers[i] << "\n";
    }

    std::string choice;
    while (true)
    {
        std::cin >> choice;
        if (!IsInteger(choice))
        {
            std::cout << "Please enter a valid integer.\n";
        }
        else if (std::stoi(choice) < 1 || std::stoi(choice) > answers.size())
        {
            std::cout << "Invalid choice.\n";
        }
        else
        {
            std::string answer = answers[std::stoi(choice) - 1];
            return answer.substr(0, answer.find(" "));
        }
    }
}

void Display::ShowTitle()
{
    std::cout << "=== ARENA LITE - Combat au tour par tour ===\n\n";
}

void Display::ShowFighterPrompt(int playerNumber)
{
    std::cout << "--- Joueur " << playerNumber << ", choisis ta creature ---" << std::endl;
}

void Display::ShowMatchup(const std::string& player1, const std::string& fighter1, const std::string& player2, const std::string& fighter2)
{
    std::cout << "\n>> " << player1 << " (" << fighter1 << ") VS " << player2 << " (" << fighter2 << ") - FIGHT!\n";
}

void Display::ShowTurn(int turn)
{
    std::cout << "\n--- Tour " << turn << " ---\n";
}

void Display::ShowStatus(const std::string& fighter1Status, const std::string& fighter2Status)
{
    std::cout << "[ " << fighter1Status << " | " << fighter2Status << " ]\n\n";
}

void Display::ShowWinner(const std::string& winner)
{
    std::cout << "\n\n*** " << winner << " remporte le combat ! ***\n";
}

void Display::ShowAttack(const std::string& attacker, const std::string& target, int damage, const std::string& bonusText)
{
    std::cout << attacker << " attaque " << target << " pour " << damage << " degats !" << bonusText << "\n";
}

void Display::ShowFireSpecial(const std::string& fighter, const std::string& target, int damage)
{
    std::cout << fighter << " lance Flamme Intense sur " << target << " pour " << damage << " degats !" << std::endl;
}

void Display::ShowWaterSpecial(const std::string& fighter, int heal)
{
    std::cout << fighter << " utilise Vague Curative et recupere " << heal << " HP !" << std::endl;
}

void Display::ShowGrassSpecial(const std::string& fighter, const std::string& target)
{
    std::cout << fighter << " empoisonne " << target << " pour 3 tours !" << std::endl;
}

void Display::ShowPoison(const std::string& fighter, int damage, int remainingTurns)
{
    std::cout << "[Poison] " << fighter << " subit " << damage << " degats de poison !";
    if (remainingTurns > 0) std::cout << " (" << remainingTurns << " tours restants)";
    std::cout << std::endl;
}
