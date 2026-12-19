#ifndef __mikumoburst__EnemyCharacter__
#define __mikumoburst__EnemyCharacter__

#include "axmol.h"
#include "core/Constant.h"

USING_NS_AX;

class EnemyCharacter : public Object
{
protected:
    AX_SYNTHESIZE_READONLY(Constant::ImageEnemy, imageEnemy, ImageEnemy);
    AX_SYNTHESIZE(int, hp, Hp);
    AX_SYNTHESIZE(int, maxHp, MaxHp);
    AX_SYNTHESIZE(Sprite*, image, Image);
    
public:
    EnemyCharacter();
    ~EnemyCharacter();
    void createWithImage();
    float getHpPercentage();
    static int getDamage(int chainCount, EnemyCharacter* attacker, EnemyCharacter* defender);
};

#endif /* defined(__mikumoburst__EnemyEnemyCharacter__) */
