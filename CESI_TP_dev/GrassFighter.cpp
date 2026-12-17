#include "GrassFighter.h"

#include "GrassFighter.h"

#include "Display.h"

GrassFighter::GrassFighter(std::string name)
    : Fighter(name, ElementType::Grass, 110, 20, 15)
{
}

void GrassFighter::Special(Fighter* other)
{
    other->AddEffect(Effect::Poison, 3);
    Display::ShowGrassSpecial(mName, other->GetName());
}
