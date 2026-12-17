#include "Fighter.h"

#include "Fighter.h"

#include <random>

#include "Display.h"
#include "GameUtils.h"

Fighter::Fighter(std::string name, ElementType element, int maxHP, int attackDamage, int specialPower)
    : Entity(), mName(name), mElement(element), mMaxHP(maxHP), mHp(maxHP), mAttackDamage(attackDamage), mSpecialPower(specialPower)
{
}

const std::string Fighter::GetName() { return mName; }
int Fighter::GetHp() { return mHp; }
void Fighter::SetHp(int hp) { mHp = hp; }
int Fighter::GetMaxHp() { return mMaxHP; }
ElementType Fighter::GetElement() { return mElement; }

void Fighter::AddEffect(Effect effect, int duration)
{
    mEffects[effect] = duration;
}

std::string Fighter::GetStatus()
{
    return mName + " (" + std::to_string(mHp) + "/" + std::to_string(mMaxHP) + " HP)";
}

void Fighter::Attack(Fighter* other)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(-3, 4);
    int rng = dist(gen);

    int damage = mAttackDamage + rng;
    double mult = TypeBonus(mElement, other->GetElement());
    damage = (int)(damage * mult);
    if (damage < 1) damage = 1;
    other->SetHp(other->GetHp() - damage);
    other->SetHp(Clamp(other->GetHp(), 9999));

    std::string bonusText = mult > 1.0 ? " (super efficace!)" : mult < 1.0 ? " (pas tres efficace...)" : "";
    Display::ShowAttack(mName, other->GetName(), damage, bonusText);
}

void Fighter::Special(Fighter*)
{
}

void Fighter::UpdateEffects()
{
    for (auto it = mEffects.begin(); it != mEffects.end(); )
    {
        it->second--;
        if (it->second <= 0)
        {
            it = mEffects.erase(it);
        }
        else
        {
            if (it->first == Effect::Poison)
            {
                int poisonDamage = 8;
                mHp -= poisonDamage;
                mHp = Clamp(mHp, mMaxHP);

                Display::ShowPoison(mName, poisonDamage, it->second);
            }
            ++it;
        }
    }
}
