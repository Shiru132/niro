#pragma once
#include "Core/Types.h"
#include <string>
#include <vector>

namespace combat
{
struct CombatResult
{
    std::string winnerName;
    int gold = 0;
    int experience = 0;
    bool isPlayer = false;
    bool isPvp = false;
    std::vector<ItemId> dropped;

};
} // namespace combat
