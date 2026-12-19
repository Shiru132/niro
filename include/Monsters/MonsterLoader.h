#pragma once

#include "Monsters/Monster.h"
#include <string>

#include <vector>
class MonsterLoader
{
private:
public:
    std::vector<Monster> loadFromFile(const std::string &path);
};
