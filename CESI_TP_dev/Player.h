#pragma once

#include <string>
#include <vector>

#include "Entity.h"
#include "Fighter.h"

class Player : public Entity
{
public:
    Player(std::string name);
    void ChooseFighter();
  bool SetFighter(const std::string& type, const std::string& name);
    std::string GetName();
    std::string GetFighterName(int index);
    Fighter* GetFighter(int index);

private:
    std::string mName = "";
    std::vector<Fighter*> mFighters;
};
