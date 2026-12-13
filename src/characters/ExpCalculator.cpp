#include "characters/ExpCalculator.h"

#include "characters/Character.h"

#include <fstream>
#include <map>
#include <nlohmann/json.hpp>
#include <stdexcept>


using json = nlohmann::json;

std::map<int, int> ExperienceChecker::loadFromFileExp(const std::string& path)
{
    std::map<int, int> jsonExperience;
    std::ifstream fileItems(path);

    if (!fileItems.is_open())
    {
        throw std::runtime_error("Cannot open file: " + path);
    }

    json data = json::parse(fileItems);

    for (const auto& item : data["experience"].items())
    {

        int lvl = std::stoi(item.key());

        int requiredExp = item.value().get<int>();

        jsonExperience[lvl] = requiredExp;
    }

    std::map<int, int> totalExpByLevel;
    int totalExp = 0;

    for (const auto& [level, expForLevel] : jsonExperience)
    {
        totalExp += expForLevel;
        totalExpByLevel.emplace(level, totalExp);
    }

    return totalExpByLevel;
}
