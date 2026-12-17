#ifndef __mikumoburst__EnemyNormalCharacter__
#define __mikumoburst__EnemyNormalCharacter__

#include "axmol.h"
#include "actor/EnemyCharacter.h"

USING_NS_AX;

class EnemyNormalCharacter : public EnemyCharacter
{
public:
    AX_SYNTHESIZE_READONLY(Constant::ImageEnemy, imageEnemy, ImageEnemy);
    EnemyNormalCharacter();
    static EnemyNormalCharacter* create();
};

#endif /* defined(__mikumoburst__EnemyEnemyNormalCharacter__) */
