#pragma once

#include "Core/Types.h"

#include <optional>
#include <random>
#include <vector>

inline std::optional<std::vector<ItemId>> DropperFromMobs(
    const std::vector<DetailedDropList>& dropTable)
{
    std::vector<ItemId> droppedItems;
    droppedItems.reserve(dropTable.size());

    static std::random_device randomDevice;
    static std::mt19937 randomEngine(randomDevice());

    for (const DetailedDropList& drop : dropTable)
    {
        if (drop.chance < 0.f || drop.chance > 1.f)
        {
            continue;
        }

        std::bernoulli_distribution dropRoll(drop.chance);
        if (dropRoll(randomEngine))
        {
            droppedItems.push_back(drop.itemId);
        }
    }

    if (droppedItems.empty())
    {
        return std::nullopt;
    }
    return droppedItems;
}
