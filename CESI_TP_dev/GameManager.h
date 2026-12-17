#pragma once

#include <string>

#include "Player.h"

class GameManager
{
public:
    GameManager();
    void init();
    void Run();
    void RunHost();
    void RunClient(const std::string& serverAddress);

private:
    Player* mPlayer1;
    Player* mPlayer2;
    Player* mCurrentPlayer;
    int mTurn = 0;
    
    void PrintStatus();
	void UpdateEffects();
};
