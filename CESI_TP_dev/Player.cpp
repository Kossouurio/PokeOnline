#include "Player.h"

#include "Player.h"

#include "Display.h"
#include "FireFighter.h"
#include "GameUtils.h"
#include "GrassFighter.h"
#include "WaterFighter.h"

namespace
{
    Fighter* CreateFighter(std::string type, std::string name)
    {
        if (type == "Fire") return new FireFighter(name);
        if (type == "Water") return new WaterFighter(name);
        if (type == "Grass") return new GrassFighter(name);
        return nullptr;
    }
}

Player::Player(std::string name) : Entity(), mName(name)
{
}

void Player::ChooseFighter()
{
    std::vector<std::string> choices = GetElementTypeNames();
    for (int i = 0; i < choices.size(); i++)
    {
        switch (i)
        {
        case ElementType::Fire:
            choices[i] += " - ATK elevee, Special = gros degats";
            break;
        case ElementType::Water:
            choices[i] += " - HP elevee, Special = degats moyens";
            break;
        case ElementType::Grass:
            choices[i] += " - ATK moyenne, Special = degats faibles mais poison";
            break;
        default:
            break;
        }
    }

    std::string type = Display::AskChoice("Ton choix (1 - " + std::to_string(choices.size()) + ") :", choices);
    std::string name = Display::AskString("Nom de ta creature : ");
    SetFighter(type, name);
}

bool Player::SetFighter(const std::string& type, const std::string& name)
{
    if (name.empty() || name.size() > 32) return false;

    Fighter* fighter = CreateFighter(type, name);
    if (fighter == nullptr) return false;

    mFighters.push_back(fighter);
    return true;
}

std::string Player::GetName()
{
    return mName;
}

std::string Player::GetFighterName(int index)
{
    if (index < 0 || index >= mFighters.size()) return "";
    return mFighters[index]->GetName();
}

Fighter* Player::GetFighter(int index)
{
    if (index < 0 || index >= mFighters.size()) return nullptr;
    return mFighters[index];
}
