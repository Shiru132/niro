#pragma once
#include "Equipment.h"
#include "Core/Stats.h"
#include "Items/ItemRegistry.h"

inline Stats equipmentResult (const std::unique_ptr<ItemInstance>& item , ItemRegistry& itemRegistry){
    // STF = statsFromDefinition
    auto stf = itemRegistry.getItemDefiniton(item->getItemId());
    int damage = (stf.getDamage()+item->getBonusDamage());
    Stats statsFromEq{stf.getHp(),0,damage,stf.getDefense()};
    return statsFromEq;
};


