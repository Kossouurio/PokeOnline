#include "GameUtils.h"

int Clamp(int min, int max)
{
    if (min < 0) return 0;
    if (min > max) return max;
    return min;
}

double TypeBonus(ElementType atkType, ElementType defType)
{
    if ((atkType == 0 && defType == 2) ||
        (atkType == 2 && defType == 1) ||
        (atkType == 1 && defType == 0))
        return 1.25;

    if ((atkType == 0 && defType == 1) ||
        (atkType == 2 && defType == 0) ||
        (atkType == 1 && defType == 2))
        return 0.75;

    return 1.0;
}

std::vector<std::string> GetElementTypeNames()
{
    std::vector<std::string> names;
    for (int i = 0; i < ElementType::Count; i++)
    {
        switch (i)
        {
        case ElementType::Fire:
            names.push_back("Fire");
            break;
        case ElementType::Water:
            names.push_back("Water");
            break;
        case ElementType::Grass:
            names.push_back("Grass");
            break;
        default:
            break;
        }
    }
    return names;
}
