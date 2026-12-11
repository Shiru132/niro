#pragma once
#include "Core/Types.h"
#include "Core/Stats.h"
#include "inventory/Inventory.h"
#include "inventory/Equipment.h"
#include <cstdint>


class Character{
private:
CharacterId characterId;
ClassId classId;
std::string name;
int level = 1;
int64_t experience;
Stats stats;
int currentHp;
int currentMana;
Inventory inventory;
Equipment equipment;


public:


};