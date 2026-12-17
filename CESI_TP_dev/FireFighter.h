#pragma once

#include "Fighter.h"

class FireFighter : public Fighter
{
public:
    FireFighter(std::string name);
    void Special(Fighter* other) override;
};
