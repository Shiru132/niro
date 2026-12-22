#pragma once
    namespace combat{
    enum class DamageType{
        Physical, 
        Magic,
        Fire,
        Ice,
        Dark,
        Holy,
        Poison,
        Lightning,
    };
enum class AttackType{
    Basic,
    Skill,

};

enum class HitOutcome{
    Hit,
    Miss,
    Dodged,
    Blocked
};

}