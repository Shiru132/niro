#pragma once
#include <string>

namespace combat
{
struct CombatResult
{
    std::string winnerName;
    int gold = 0;
    int experience = 0;
    bool isPlayer =false;
    bool isPvp =false;
};
} // namespace combat