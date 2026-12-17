#ifndef __BATTLE_SCENE_H__
#define __BATTLE_SCENE_H__

#include "axmol.h"
#include "resources/EffectManager.h"
#include "actor/PlayerBattleInfo.h"
#include "actor/EnemyCharacter.h"
//#include "actor/EnemyTargetter.h"

USING_NS_AX;

class BattleScene : public Layer
{
public:
    BattleScene();
    virtual ~BattleScene();
    
    static Scene* createScene();
    CREATE_FUNC(BattleScene);

    virtual bool init() override;

    void setupGame();
    void update(float frame) override;
    void updateBySchedule(float frame);
    void updateByDefeatEnemy(float frame);

    virtual void touchOn();
    virtual void touchOff();

    // シングルタッチイベント
    bool onTouchBegan(Touch* touch, Event *event);
    void onTouchMoved(Touch* touch, Event *event);
    void onTouchEnded(Touch* touch, Event *event);
    void onTouchCancelled(Touch* touch, Event *event);

//    // マルチタッチイベント
//    virtual void onTouchesBegan(const std::vector<Touch*>& touches, Event *event);
//    virtual void onTouchesMoved(const std::vector<Touch*>& touches, Event *event);
//    virtual void onTouchesEnded(const std::vector<Touch*>& touches, Event *event);
//    virtual void onTouchesCancelled(const std::vector<Touch*>& touches, Event *event);


private:
    enum ZOrder
    {
        Bg = 0,
        Enemy,
//        EnemyTargetter,
        PlayerCutIn,
        BattleEffect,
        TouchEffect,
        TouchEffectSub,
        EnemyHp,
        PlayerBp,
        PersonaHp,
        Status,
        Font,
    };
    
    EffectManager* effectManager;
    MotionStreak *touchEffectMotion;
    std::vector<std::string> bgImageList;

//    EventListenerTouchAllAtOnce* listener;
    EventListenerTouchOneByOne* listener;
    NodeGrid* nodeGrid;
//    NodeGrid* targetGrid;
    PlayerBattleInfo* playerInfo;
    ProgressTimer* playerBpBar;
    EnemyCharacter* enemyData;
//    EnemyTargetter* enemyTargetter;
    ProgressTimer* enemyHpBar;
    Label* gameTimeLabel;
    
    int gameTime;
    int upGameTime;
    bool gameEndFlg;
    int burstTime;
    bool burstCutInFlg;
    
    void initBattleResult();
    void initBackground();
    void initPlayerInfo();
    void initEnemy();
    void initStatusLayer();
    void initTouchEvent();

    void startBurstTime();
    void endBattle();
    void replaceScene();
};

#endif /* defined(__BATTLE_SCENE_H__) */
