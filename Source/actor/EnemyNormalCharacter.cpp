#include "actor/EnemyNormalCharacter.h"
#include "core/Constant.h"

USING_NS_AX;

EnemyNormalCharacter::EnemyNormalCharacter()
: imageEnemy(Constant::EnemyNormal)
{
}

EnemyNormalCharacter* EnemyNormalCharacter::create()
{
    EnemyNormalCharacter *character = new EnemyNormalCharacter();
    if (character)
    {
        character->autorelease();
        character->createWithImage();
        return character;
    }
    AX_SAFE_DELETE(character);
    return NULL;
}
