#ifndef __GAME_MANAGER__
#define __GAME_MANAGER__

#include "axmol.h"
#include "core/Constant.h"

enum ScreenMode {
    ScreenModeSd,
    ScreenModeHd,
};

enum BattleMode {
    BattleModeNormal,
    BattleModeBoss,
};

class GameManager
{
private:
    GameManager();
    static GameManager* instance;
    Constant::CharaSelect charaSelect;
    AX_SYNTHESIZE(int, battleRank, BattleRank);
    AX_SYNTHESIZE(BattleMode, battleMode, BattleMode);
    
public:
    static GameManager* getInstance();
    
    void initialize();
    
    ScreenMode screenMode;
    bool isScreenModeSd();
    bool isScreenModeHd();

    void setCharaSelect(Constant::CharaSelect charaSelect);
    Constant::CharaSelect getCharaSelect();
    bool isCharaSelectConoha();
    bool isCharaSelectAnzu();
    
    bool isBattleModeNormal();
    bool isBattleModeBoss();
    
    int battleDamagePoint;
    int tapCount;
    int burstCount;

};

#endif /* defined(__GAME_MANAGER__) */
