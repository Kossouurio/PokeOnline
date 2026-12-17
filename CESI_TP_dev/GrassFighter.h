#pragma once

#include "Fighter.h"

class GrassFighter : public Fighter
{
public:
    GrassFighter(std::string name);
    void Special(Fighter* other) override;
};
