#pragma once

#include "Combat/Monster.h"
#include <string>

#include <vector>
class MonsterLoader
{
private:
public:
    std::vector<Monster> loadFromFile(const std::string &path);
};