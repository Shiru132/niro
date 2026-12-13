#pragma once

#include "core/Stats.h"

#include <stdexcept>

class StatsCalculator
{
public:
    static Stats calculateForLevel(const Stats& baseStats, const Stats& statGrowth, int level)
    {
        if (level <= 0)
        {
            throw std::invalid_argument("Poziom musi byc wiekszy badz rowny 1!");
        }

        return baseStats + statGrowth * (level - 1);
    }
};
