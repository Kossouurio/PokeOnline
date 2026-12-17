#pragma once

#include <string>
#include <vector>

#include "GameTypes.h"

int Clamp(int min, int max);
double TypeBonus(ElementType atkType, ElementType defType);
std::vector<std::string> GetElementTypeNames();
