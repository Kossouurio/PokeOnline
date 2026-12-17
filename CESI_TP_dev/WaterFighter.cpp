#include "WaterFighter.h"

#include "WaterFighter.h"

#include <random>

#include "Display.h"
#include "GameUtils.h"

WaterFighter::WaterFighter(std::string name)
    : Fighter(name, ElementType::Water, 120, 18, 30)
{
}

void WaterFighter::Special(Fighter*)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-3, 4);
    int rng = dist(gen);

    int heal = mSpecialPower + rng;
    mHp += heal;
    mHp = Clamp(mHp, mMaxHP);
    Display::ShowWaterSpecial(mName, heal);
}
