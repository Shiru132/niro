#pragma once

struct Stats
{
    int maxHp = 0;
    int maxMana = 0;
    int Damage = 0;
    int Defense = 0;
};

constexpr Stats operator+(const Stats &a, const Stats &b)
{
    return {a.maxHp + b.maxHp, a.maxMana + b.maxMana, a.Damage + b.Damage, a.Defense + b.Defense};
}
constexpr Stats operator-(const Stats &a, const Stats &b)
{
    return {a.maxHp - b.maxHp, a.maxMana - b.maxMana, a.Damage - b.Damage, a.Defense - b.Defense};
}
constexpr Stats operator*(const Stats &stats, int levels)
{
    return {stats.maxHp * levels,
            stats.maxMana * levels,
            stats.Damage * levels,
            stats.Defense * levels};
}
constexpr bool operator==(const Stats &a, const Stats &b)
{
    return 
        a.maxHp == b.maxHp&&
        a.maxMana == b.maxMana&&
        a.Damage == b.Damage&&
        a.Defense == b.Defense;
}