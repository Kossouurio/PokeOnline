#pragma once

#include <map>
#include <string>

#include "Entity.h"
#include "GameTypes.h"

class Fighter : public Entity
{
public:
    Fighter(std::string name, ElementType element, int maxHP, int attackDamage, int specialPower);

    const std::string GetName();
    int GetHp();
    void SetHp(int hp);
    int GetMaxHp();
    ElementType GetElement();
    void AddEffect(Effect effect, int duration);
    std::string GetStatus();
    virtual void Attack(Fighter* other);
    virtual void Special(Fighter* other);
    void UpdateEffects();

protected:
    std::string mName = "";
    ElementType mElement = ElementType::None;
    int mMaxHP = 0;
    int mHp = 0;
    int mAttackDamage = 0;
    int mSpecialPower = 0;
    std::map<Effect, int> mEffects;
};
