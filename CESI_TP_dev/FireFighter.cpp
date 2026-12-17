#include "FireFighter.h"

#include "FireFighter.h"

#include <random>

#include "Display.h"
#include "GameUtils.h"

FireFighter::FireFighter(std::string name)
    : Fighter(name, ElementType::Fire, 100, 25, 40)
{
}

void FireFighter::Special(Fighter* other)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-5, 6);
    int rng = dist(gen);

    int damage = mSpecialPower + rng;
    double mult = TypeBonus(mElement, other->GetElement());
    damage = (int)(damage * mult);
    if (damage < 1) damage = 1;
    other->SetHp(other->GetHp() - damage);
    other->SetHp(Clamp(other->GetHp(), 9999));
    Display::ShowFireSpecial(mName, other->GetName(), damage);
}
