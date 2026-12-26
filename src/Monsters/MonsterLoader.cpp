#include "Monsters/MonsterLoader.h"
#include "Core/Types.h"

#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <stdexcept>

using json = nlohmann::json;

std::vector<Monster> MonsterLoader::loadFromFile(const std::string& path)
{
    std::vector<Monster> jsonMonsters;
    std::ifstream fileItems(path);
    if (!fileItems.is_open())
    {
        throw std::runtime_error("Cannot open Monsters.json");
    }
    json data = json::parse(fileItems);
    for (const auto& oneMonster : data["monsters"])
    {
        std::vector<DetailedDropList>dropList;
        int monsterId = oneMonster.at("id");
        std::string name = oneMonster.at("name");
        std::string description = oneMonster.at("description");
        int lvl = oneMonster.at("level");
        int maxHp = oneMonster.at("hp");
        int damage = oneMonster.at("damage");
        int defense = oneMonster.at("defense");
        int expReward = oneMonster.at("experienceReward");
        int goldReward = oneMonster.at("goldReward");
        for (const auto& drop : oneMonster.at("dropTable"))
        {
            DetailedDropList dropJson{ItemId(drop.at("itemId")), drop.at("dropChance")};
            dropList.emplace_back(dropJson);
        }
        MonsterId constructorClassId(monsterId);
        Monster monster(constructorClassId, name, description, lvl, maxHp, damage, defense, expReward,
                                        goldReward,dropList);
        jsonMonsters.emplace_back(monster);
    }
    return jsonMonsters;
}
