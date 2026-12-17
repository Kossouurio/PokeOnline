#pragma once

#include "Fighter.h"

class WaterFighter : public Fighter
{
public:
    WaterFighter(std::string name);
    void Special(Fighter* other) override;
};
