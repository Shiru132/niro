#pragma once
#include "Monsters/Monster.h"
#include "Core/Types.h"


#include <unordered_map>
#include <vector>

class MonsterRegistry
{
private:
    std::unordered_map<MonsterId, Monster, MonsterIdHash> monsterRegistry;

public:
    MonsterRegistry(const std::vector<Monster>& monsters);
    void add(const Monster& monster);

    const Monster& getMonster(const MonsterId& monsterId) const;
};
