#include "Monsters/MonsterRegistry.h"
#include <stdexcept>
MonsterRegistry::MonsterRegistry(const std::vector<Monster> &monsters)
{
    for (const Monster &monster : monsters)
    {
        add(monster);
    }
}

void MonsterRegistry::add(const Monster &monster)
{
    auto result = monsterRegistry.emplace(monster.getMonsterId(), monster);
    if (!result.second)
    {
        throw std::invalid_argument("dane monsterId już istnieje\n");
    }
}
const Monster &MonsterRegistry::getMonster(const MonsterId &monsterId) const
{
    auto it = monsterRegistry.find(monsterId);
    if (it == monsterRegistry.end())
    {
        throw std::out_of_range("nie ma podanego monsterId\n");
    }

    return it->second;
}
