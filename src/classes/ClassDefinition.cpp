#include "classes/ClassDefinition.h"

#include "Core/Types.h"
#include "classes/StatsCalculator.h"

#include <stdexcept>
#include <vector>


std::vector<std::string> classes = {"Warrior", "Mage", "Archer", "Assassin", "Paladin", "Necromancer", "Druid"};
// funkcja w anonimowym namespace (widac ją tylko w tym .cpp)
namespace
{
bool hasNegativeValue(const Stats& stats)
{
    return stats.maxHp < 0 || stats.maxMana < 0 || stats.Damage < 0 || stats.Defense < 0;
}
bool checkName(const std::string& name)
{
    for (auto i : classes)
    {
        if (i == name)
        {
            return true;
        }
    }
    return false;
}
} // namespace
ClassDefinition::ClassDefinition(ClassId classId, const std::string& name, const std::string& description,
                                 Stats baseStats, Stats statGrowth)
    : classId(classId), name(name), description(description), baseStats(baseStats), statGrowth(statGrowth)
{

    if (!checkName(name))
    {
        throw std::invalid_argument("Nie wybrano odpowiedniej klasy postaci!(Mage/Archer/Warrior) Ty wybrales: " +
                                    name);
    }
    if (classId.getClassId() > classes.size())
    {
        throw std::out_of_range("Podane id Klasy nie istnieje w Classes.json");
    }
    if (description.empty())
    {
        throw std::invalid_argument("Nie podano opisu klasy postaci");
    }
    if (baseStats.maxHp <= 0)
    {
        throw std::invalid_argument("baseStats.hp musi byc wiekszy od 0");
    }
    if (hasNegativeValue(baseStats))
    {
        throw std::invalid_argument("baseStats nie moze miec wartosci ujemnych");
    }
    if (hasNegativeValue(statGrowth))
    {
        throw std::invalid_argument("statGrowth nie moze miec wartosci ujemnych");
    }
}
Stats ClassDefinition::getStatsForLevel(int level) const
{
    return calculateForLevel(baseStats, statGrowth, level);
}
