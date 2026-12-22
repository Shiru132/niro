#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "Characters/Character.h"
#include "Classes/ClassDefinition.h"
#include "Combat/Battler.h"
// arrange // act //assert/
class CharacterTest : public ::testing::Test
{
protected:
    //arrange
    CharacterId characterId{1};
    ClassId classId{1};
    ExpTable expTable;
    const std::string name{"Testowa"};
    const Stats baseStats{100, 50, 20, 10};
    const Stats statGrowth{10, 5, 4, 2};
    const ClassDefinition classDefinition{
        classId, "Warrior", "A test class.", baseStats, statGrowth};
};

TEST_F(CharacterTest, KeepsIdentityAndStartsWithBaseStats)
{
    // act
    Character character(characterId, classDefinition, name, expTable);

    // assert
    EXPECT_EQ(character.getCharacterId(), characterId);
    EXPECT_EQ(character.getClassId(), classId);
    EXPECT_EQ(character.getName(), name);
    EXPECT_EQ(character.getLvl(), 1);
    EXPECT_EQ(character.getStats(), baseStats);
}

TEST_F(CharacterTest, RejectsEmptyName)
{
  
    const std::string emptyName;

  
    EXPECT_THROW(
        Character characterWithEmptyName(characterId, classDefinition, emptyName, expTable),
        std::invalid_argument);
}

TEST_F(CharacterTest, LevelsUpAfterReceivingExperience)
{
  
    Character character(characterId, classDefinition, name,expTable);

    
    character.addExperience(5000);

  
    EXPECT_EQ(character.getLvl(), 7);
    EXPECT_EQ(character.getExperience(), 5000);
}

TEST_F(CharacterTest, RecalculatesStatsAfterLevelUp)
{
 
    Character character(characterId, classDefinition, name,expTable);

    
    character.addExperience(5000);


    const Stats expectedStats = classDefinition.getStatsForLevel(character.getLvl());
    EXPECT_EQ(character.getStats(), expectedStats);
}