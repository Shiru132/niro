#include "Monsters/Monster.h"

#include "Core/Types.h"

#include <stdexcept>


Monster::Monster(MonsterId monsterId, std::string name, std::string description,int lvl, int maxHp, int damage, int defense,
                 int expReward, int goldReward, std::vector<DetailedDropList> drops)
    : monsterId(monsterId), description(std::move(description)),lvl(lvl), maxHp(maxHp),actualHp(maxHp), damage(damage),
      defense(defense), expReward(expReward), goldReward(goldReward),dropList(std::move(drops))
{
    if(monsterId.getMonsterId()<=0){
        throw std::out_of_range("Niepoprawne monsterId");
    }
    if (name.empty())
    {
        throw std::invalid_argument("Nazwa potwora nie może być pusta");
    }
    this->name = std::move(name);

    if (maxHp < 1 || damage < 1 || defense < 0 || expReward < 0 || goldReward < 0 ||lvl<1)
    {
        throw std::invalid_argument("intowe argumenty w monster nie moga byc ujemne");
    }
    
}
void Monster::takeDamage(int amount)
{
    if (amount <= 0)
        return;

    actualHp = std::max(0, actualHp - amount);
}
