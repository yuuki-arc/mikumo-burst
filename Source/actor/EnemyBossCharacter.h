#ifndef __mikumoburst__EnemyBossCharacter__
#define __mikumoburst__EnemyBossCharacter__

#include "axmol.h"
#include "actor/EnemyCharacter.h"

USING_NS_AX;

class EnemyBossCharacter : public EnemyCharacter
{
public:
    AX_SYNTHESIZE_READONLY(Constant::ImageEnemy, imageEnemy, ImageEnemy);
    EnemyBossCharacter();
    static EnemyBossCharacter* create();
};

#endif /* defined(__mikumoburst__EnemyEnemyBossCharacter__) */
