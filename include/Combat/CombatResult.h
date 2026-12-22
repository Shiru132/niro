#pragma once
#include "CombatTypes.h"

namespace combat{
struct CombatResult{
    HitOutcome outcome;
    DamageType damageType;
    int damageDealt{0};
    int targetMaxHp;
    int targetHpAfter;
    bool isCritical{false};
    bool targetDied{false};
};
}