#pragma once

#include <string>
#include <vector>

class Display
{
public:
  static void ShowMessage(const std::string& message);
    static std::string AskString(const std::string& question);
    static std::string AskChoice(const std::string& question, const std::vector<std::string>& answers);

    static void ShowTitle();
    static void ShowFighterPrompt(int playerNumber);
    static void ShowMatchup(const std::string& player1, const std::string& fighter1, const std::string& player2, const std::string& fighter2);
    static void ShowTurn(int turn);
    static void ShowStatus(const std::string& fighter1Status, const std::string& fighter2Status);
    static void ShowWinner(const std::string& winner);
    static void ShowAttack(const std::string& attacker, const std::string& target, int damage, const std::string& bonusText);
    static void ShowFireSpecial(const std::string& fighter, const std::string& target, int damage);
    static void ShowWaterSpecial(const std::string& fighter, int heal);
    static void ShowGrassSpecial(const std::string& fighter, const std::string& target);
    static void ShowPoison(const std::string& fighter, int damage, int remainingTurns);
};
