#ifndef __mikumoburst__PlayerBattleInfo__
#define __mikumoburst__PlayerBattleInfo__

#include "axmol.h"
#include "core/Constant.h"

USING_NS_AX;

class PlayerBattleInfo : public Object
{
private:
    AX_SYNTHESIZE(int, rank, Rank);
    AX_SYNTHESIZE(int, bp, Bp);
    AX_SYNTHESIZE(int, tapCount, TapCount);
    AX_SYNTHESIZE(int, burstCount, BurstCount);
    AX_SYNTHESIZE(Sprite*, iconImage, IconImage);
    AX_SYNTHESIZE(Sprite*, cutInImage1, CutInImage1);
    AX_SYNTHESIZE(Sprite*, cutInImage2, CutInImage2);
    AX_SYNTHESIZE(Sprite*, cutInImage3, CutInImage3);
    
public:
    PlayerBattleInfo();
    ~PlayerBattleInfo();
    static PlayerBattleInfo* create(Constant::CharaSelect charaSelect);
    float getBpPercentage();
    void incrementTapCount();
    void incrementBurstCount();
    void upBpGauge();
};

#endif /* defined(__mikumoburst__EnemyPlayerBattleInfo__) */
