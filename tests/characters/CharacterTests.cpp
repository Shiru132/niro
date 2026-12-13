#include <gtest/gtest.h>
#include <stdexcept>
#include "characters/Character.h"


TEST(CharacterTest, ValidationTest){
    
CharacterId characterId(1);
ClassId classId (1);
std::string name = "Testowa";
std::string nameThrow;
Stats baseStats{100, 50, 20, 10};
Stats statGrowth{10, 5, 4, 2};
ClassDefinition classDefinition(classId, "Warrior", "A test class.", baseStats, statGrowth);


Character character(characterId,classDefinition, name);
Character characterThrow(characterId,classDefinition, name);
character.getCharacterId();
character.getClassId();
character.getName();
ASSERT_EQ(character.getCharacterId(), characterId);
ASSERT_EQ(character.getClassId(), classId);
ASSERT_EQ(character.getName(), name);
ASSERT_THROW(Character characterThrow(characterId,classDefinition, nameThrow);, std::invalid_argument);

}
TEST(CharacterTest, LvlUpTest){
    
CharacterId characterId(1);
ClassId classId (1);
std::string name = "Testowa";
Stats baseStats{100, 50, 20, 10};
Stats statGrowth{10, 5, 4, 2};
ClassDefinition classDefinition(classId, "Warrior", "A test class.", baseStats, statGrowth);



Character character(characterId,classDefinition, name);

character.addExperience(5000);
ASSERT_EQ(character.getLvl(), 7);
ASSERT_EQ(character.getExperience(), 5000);

}
TEST(CharacterTest, StatsTest){
    
CharacterId characterId(1);
ClassId classId (1);
std::string name = "Testowa";
Stats baseStats{100, 50, 20, 10};
Stats statGrowth{10, 5, 4, 2};
ClassDefinition classDefinition(classId, "Warrior", "A test class.", baseStats, statGrowth);



Character character(characterId,classDefinition, name);
character.getClassId();
character.getName();
ASSERT_EQ(character.getStats().maxHp, baseStats.maxHp);
character.addExperience(5000);

ASSERT_EQ(character.getStats().maxHp, baseStats.maxHp+(statGrowth.maxHp*(character.getLvl()-1)));

}
