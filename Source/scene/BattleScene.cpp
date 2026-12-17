#include "scene/BattleScene.h"
#include "core/GameRandom.h"
#include "scene/ResultScene.h"
#include "core/Constant.h"
#include "core/GameManager.h"
#include "resources/UserDataStore.h"
#include "factory/CharacterCreator.h"
#include "actor/EnemyCharacter.h"
#include "actor/EnemyNormalCharacter.h"
#include "actor/EnemyBossCharacter.h"
//#include "actor/EnemyTargetter.h"
#include "resources/EffectManager.h"
#include "resources/SoundManager.h"
#include "factory/TextCreator.h"
#include "factory/BattleActionCreator.h"
#include <random>

USING_NS_AX;

BattleScene::BattleScene()
: bgImageList(Constant::BG_IMAGE_LIST())
, gameTime(Constant::GAME_TIME)
, upGameTime(0)
, gameEndFlg(false)
, burstTime(0)
, burstCutInFlg(false)
, effectManager(nullptr)
, listener(nullptr)
, playerInfo(nullptr)
, enemyData(nullptr)
{
}

BattleScene::~BattleScene()
{
    AX_SAFE_RELEASE(playerInfo);
    AX_SAFE_RELEASE(enemyData);
    AX_SAFE_DELETE(effectManager);
}

Scene* BattleScene::createScene()
{
    auto scene = Scene::create();
    scene->addChild(BattleScene::create());
    return scene;
}

/**
 初期化
 */
bool BattleScene::init()
{
    AXLOGD("init-start");
    if(!Layer::init())
    {
        return false;
    }

    initBattleResult();
    initBackground();
    initPlayerInfo();
    initEnemy();
    initStatusLayer();
    
    // 数値を初期化
    gameTime = Constant::GAME_TIME;
    upGameTime = 0;
    gameEndFlg = false;
    burstTime = 0;
    burstCutInFlg = false;
    
    // BGM
    if (GameManager::getInstance()->isBattleModeNormal())
    {
        SoundManager::playBGM("bgm_battle", true);
    }
    else
    {
        SoundManager::playBGM("bgm_battle_boss", true);
    }
    
    // SE
    for (auto& kv : Constant::EFFECT_LIST()) {
        Constant::StringVector effectList = (Constant::StringVector)(kv.second);
        Constant::StringVector::const_iterator iterator = effectList.begin();
        while (iterator != effectList.end()) {
            SoundManager::preloadSE(*iterator);
            AXLOGD("preloadSE:{}", (*iterator).c_str());
            iterator++;
        }
    }

    // 開始テキスト表示
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    Label* label = TextCreator::create("BATTLE START!", Vec2(0,0));
    label->setAnchorPoint(Vec2(0.5, 0.5));
    label->setScale(BM_FONT_SIZE64(32));
    label->getFontAtlas()->setAliasTexParameters();
    this->addChild(label, ZOrder::Font);
    
    // ゲーム開始アニメーション
    float marginX = label->getContentSize().width * 2;
    float x = origin.x + visibleSize.width / 2;
    float y = origin.y + visibleSize.height / 2;
    label->setPosition(Vec2(x+marginX,y));
    label->runAction(
                     Sequence::create(
                                      DelayTime::create(1.0f),
                                      MoveTo::create(0.5f, Vec2(x, y)),
                                      DelayTime::create(1.0f),
                                      MoveTo::create(0.5f, Vec2(-marginX, y)),
                                      CallFunc::create([this](){this->setupGame();}), // 開始処理を呼び出し
                                      RemoveSelf::create(),
                                      nullptr
                                      )
                     );
    
    AXLOGD("init-end");
    return true;
}

void BattleScene::setupGame()
{
    this->effectManager = new EffectManager();
    this->schedule(AX_SCHEDULE_SELECTOR(BattleScene::updateBySchedule), 1.0f);
    this->scheduleUpdate();
    initTouchEvent();
}

/**
 バトルリザルト数値を初期化
 */
void BattleScene::initBattleResult()
{
    GameManager::getInstance()->battleDamagePoint = 0;
    GameManager::getInstance()->tapCount = 0;
    GameManager::getInstance()->burstCount = 0;
}

/**
 背景を初期化
 */
void BattleScene::initBackground()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    int num = GameRandom::next() % bgImageList.size();
    Sprite* background = Sprite::createWithSpriteFrameName(StringUtils::format("%s.png", bgImageList.at(num).c_str()));
    background->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                  origin.y + visibleSize.height / 2));
    
    float scale = Director::getInstance()->getContentScaleFactor();
    background->setScale(background->getScale()*scale, background->getScale()*scale);
    
    this->addChild(background, ZOrder::Bg);
}

/**
 プレイヤー情報を初期化
 */
void BattleScene::initPlayerInfo()
{
    playerInfo = PlayerBattleInfo::create(GameManager::getInstance()->getCharaSelect());
    playerInfo->retain();
    playerInfo->setRank(GameManager::getInstance()->getBattleRank());
    playerInfo->setBp(0);
    this->addChild(playerInfo->getIconImage(), ZOrder::PlayerBp);

    playerInfo->getCutInImage1()->setVisible(false);
    this->addChild(playerInfo->getCutInImage1(), ZOrder::PlayerCutIn);
    playerInfo->getCutInImage2()->setVisible(false);
    this->addChild(playerInfo->getCutInImage2(), ZOrder::PlayerCutIn);
    playerInfo->getCutInImage3()->setVisible(false);
    this->addChild(playerInfo->getCutInImage3(), ZOrder::PlayerCutIn);
}

/**
 敵キャラクターを初期化
 */
void BattleScene::initEnemy()
{
    if (GameManager::getInstance()->isBattleModeNormal())
    {
        enemyData = EnemyNormalCharacter::create();
    }
    else
    {
        enemyData = EnemyBossCharacter::create();
    }
    enemyData->retain();
    
    nodeGrid = NodeGrid::create();
    nodeGrid->addChild(enemyData->getImage());
    this->addChild(nodeGrid, ZOrder::Enemy);
}

/**
 ステータスレイヤーを初期化
 */
void BattleScene::initStatusLayer()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // 時間制限
    Vec2 point;
    point = Vec2(origin.x + visibleSize.width * 9 / 10,
                  origin.y + visibleSize.height * 9 / 10);
    gameTimeLabel = TextCreator::create(StringUtils::toString(gameTime), point);
    gameTimeLabel->setAnchorPoint(Vec2(0.5, 0.5));
    gameTimeLabel->setScale(BM_FONT_SIZE64(32));
    gameTimeLabel->getFontAtlas()->setAliasTexParameters();
    this->addChild(gameTimeLabel, ZOrder::Font);
    
    // HP
    Sprite* hpFrame = Sprite::createWithSpriteFrameName("hp_frame.png");
    hpFrame->setPosition(Vec2(origin.x + visibleSize.width / 2,
                               origin.y + visibleSize.height * 9 / 10));
    addChild(hpFrame, ZOrder::EnemyHp);
    
    Sprite* hp = Sprite::createWithSpriteFrameName("hp.png");
    enemyHpBar = ProgressTimer::create(hp);
    enemyHpBar->setPosition(Vec2(hpFrame->getContentSize().width / 2, hpFrame->getContentSize().height / 2));
    enemyHpBar->setType(ProgressTimer::Type::BAR);
    enemyHpBar->setMidpoint(Vec2::ZERO);
    enemyHpBar->setBarChangeRate(Vec2(1, 0));
    enemyHpBar->setPercentage(enemyData->getHpPercentage());
    hpFrame->addChild(enemyHpBar);

//    // ランク
//    std::string battleRank = std::to_string(GameManager::getInstance()->getBattleRank());
//    point = Vec2(origin.x + visibleSize.width * 1.5 / 10,
//                  origin.y + visibleSize.height * 0.5 / 10);
//    Label* rankLabel = TextCreator::create(battleRank, point);
//    rankLabel->setAnchorPoint(Vec2(0.5, 0.5));
//    rankLabel->getFontAtlas()->setAliasTexParameters();
//    this->addChild(rankLabel, ZOrder::Font);
    
    // BP
    Sprite* bpFrame = Sprite::createWithSpriteFrameName("ep_frame.png");
    bpFrame->setPosition(Vec2(origin.x + visibleSize.width * 6 / 10,
                               origin.y + visibleSize.height * 1 / 10));
    addChild(bpFrame, ZOrder::PlayerBp);
    
    Sprite* bp = Sprite::createWithSpriteFrameName("ep.png");
    playerBpBar = ProgressTimer::create(bp);
    playerBpBar->setPosition(Vec2(bpFrame->getContentSize().width / 2, bpFrame->getContentSize().height / 2));
    playerBpBar->setType(ProgressTimer::Type::BAR);
    playerBpBar->setMidpoint(Vec2::ZERO);
    playerBpBar->setBarChangeRate(Vec2(1, 0));
    playerBpBar->setPercentage(playerInfo->getBpPercentage());
    bpFrame->addChild(playerBpBar);
}

/**
 タッチイベントを初期化
 */
void BattleScene::initTouchEvent()
{
    touchOn();
    
    // タッチエフェクト
//    Sprite* effect = Sprite::createWithSpriteFrameName("touchEffect.png");
//    touchEffectMotion = MotionStreak::create(1.0, 0.5f, 40.0f, Color3B(87,174,155), effect->getTexture());
//    addChild(touchEffectMotion, ZOrder::TouchEffect);
}

/**
 *  定期更新（1秒毎）
 *
 *  @param frame フレーム
 */
void BattleScene::updateBySchedule(float frame)
{
    AXLOGD("updateBySchedule-start");
    // ゲームエンドおよびカットインアニメーション時は処理しない
    if (gameEndFlg || burstCutInFlg) return;

    if (gameTime <= 0)
    {
        Constant::StringVector list = Constant::VOICE_LIST(GameManager::getInstance()->getCharaSelect(),
                                                           Constant::Voice::BattleEnd);
        int num = GameRandom::next() % list.size();
        SoundManager::playVoice(list[num]);
        
        endBattle();
        return;
    }
    
    gameTime--;
    AXLOGD("updateBySchedule-gameTime:{}", gameTime);
    AXLOGD("updateBySchedule-burstTime: {}", burstTime);
    if (burstTime > 0)
    {
        burstTime--;
    }
    
    gameTimeLabel->setString(StringUtils::toString(gameTime));
    if (burstTime > 0)
    {
        gameTimeLabel->setColor(Color3B::MAGENTA);
    }
    else
    {
        gameTimeLabel->setColor(Color3B(255,255,255));
    }
    AXLOGD("updateBySchedule-end");
}

/**
 *  定期更新（フレーム毎）
 *
 *  @param frame フレーム
 */
void BattleScene::update(float frame)
{
//    AXLOGD("update-start");
    // ゲームエンドおよびカットインアニメーション時は処理しない
    if (gameEndFlg || burstCutInFlg) return;
    
    // バーストタイム開始
    if (playerInfo->getBp() == Constant::MAX_PLAYER_BP)
    {
        AXLOGD("update-ep-break BP: {}", playerInfo->getBp());
        AXLOGD("update-ep-break burstTime: {}", burstTime);

        // ボイス再生
        if (GameManager::getInstance()->isBattleModeNormal())
        {
            Constant::StringVector list;
            list = Constant::VOICE_LIST(GameManager::getInstance()->getCharaSelect(),
                                        Constant::Voice::BurstAttack);
            int num = GameRandom::next() % list.size();
            
            SoundManager::playVoice(list[num]);
        }
        else
        {
            Constant::StringVector list;
            Constant::CharaSelect charaSelect;
            int num;
            int burstNum = playerInfo->getBurstCount() % 3;
            switch (burstNum) {
                case 0:
                    charaSelect = Constant::CharaSelect::Conoha;
                    list = Constant::VOICE_LIST(charaSelect, Constant::Voice::BurstAttack);
                    num = GameRandom::next() % list.size();
                    SoundManager::playVoice(list[num]);
                    break;
                case 1:
                    charaSelect = Constant::CharaSelect::Anzu;
                    list = Constant::VOICE_LIST(charaSelect, Constant::Voice::BurstAttack);
                    num = GameRandom::next() % list.size();
                    SoundManager::playVoice(list[num]);
                    break;
                case 2:
                    list = Constant::VOICE_LIST(Constant::CharaSelect::Conoha, Constant::Voice::BurstAttack);
                    num = GameRandom::next() % list.size();
                    SoundManager::playVoice(list[num]);
                    list = Constant::VOICE_LIST(Constant::CharaSelect::Anzu, Constant::Voice::BurstAttack);
                    num = GameRandom::next() % list.size();
                    SoundManager::playVoice(list[num]);
                    break;
            }
        }
        
        if (burstTime == 0)
        {
            // カットインアニメーション
            burstCutInFlg = true;
            CallFunc* callback = CallFunc::create([this](){this->startBurstTime();}); // 開始処理を呼び出し
            Sprite* cutInImage;
            int burstNum = playerInfo->getBurstCount() %
                      (GameManager::getInstance()->isBattleModeNormal() ? 2 : 3); // 通常２パターン、ボスバトルは３パターン
            switch (burstNum) {
                case 0:  cutInImage = playerInfo->getCutInImage1(); break;
                case 1:  cutInImage = playerInfo->getCutInImage2(); break;
                case 2:  cutInImage = playerInfo->getCutInImage3(); break;
                default: cutInImage = playerInfo->getCutInImage1(); break;
            }
            
            cutInImage->runAction(
                BattleActionCreator::burstCutIn(cutInImage, callback));
        }
        else
        {
            // バーストタイム中の場合はカットイン省略
            this->startBurstTime();
        }
    }
    
    // 敵撃破
    if (enemyData->getHp() == 0)
    {
        touchOff();
        gameEndFlg = true;
        nodeGrid->runAction(BattleActionCreator::defeatEnemy());
        this->scheduleOnce(AX_SCHEDULE_SELECTOR(BattleScene::updateByDefeatEnemy), 5.0f);
    }
//    AXLOGD("update-end");
}

/**
 *  バースト開始時に行う処理
 *
 */
void BattleScene::startBurstTime()
{
    playerInfo->getCutInImage1()->setVisible(false);
    playerInfo->incrementBurstCount();
    playerInfo->setBp(0);
    burstTime = Constant::MAX_BURST_TIME;

    // バーストによるゲームタイム増加の許容判定
    if (upGameTime < Constant::MAX_UP_GAME_TIME)
    {
        gameTime += Constant::BURST_GAME_TIME_INCREMENT;
        upGameTime += Constant::BURST_GAME_TIME_INCREMENT;

        // ゲームタイムUPエフェクト
        std::string str = "+" + StringUtils::toString(Constant::BURST_GAME_TIME_INCREMENT);
        auto sprite = Label::createWithBMFont(Constant::NORMAL_FONT(), str);
        sprite->setPosition(gameTimeLabel->getContentSize().width / 2, gameTimeLabel->getContentSize().height / 2);
        sprite->setAlignment(TextHAlignment::CENTER);
        sprite->setAnchorPoint(Vec2(-0.5, -1));
        sprite->setScale(BM_FONT_SIZE64(24));
        sprite->setColor(Color3B::MAGENTA);
        this->addChild(sprite);
        
        // エフェクト生成
        sprite->runAction(BattleActionCreator::attackToEnemy());
    }

    burstCutInFlg = false;
}

/**
 *  敵撃破時に行う処理
 *
 *  @param frame フレーム
 */
void BattleScene::updateByDefeatEnemy(float frame)
{
    Constant::StringVector list = Constant::VOICE_LIST(GameManager::getInstance()->getCharaSelect(),
                                                       Constant::Voice::EnemyDefeat);
    int num = GameRandom::next() % list.size();
    
    SoundManager::playVoice(list[num]);
    
    endBattle();
}

/**
 *  バトル終了処理
 */
void BattleScene::endBattle()
{
    this->unschedule(AX_SCHEDULE_SELECTOR(BattleScene::updateBySchedule));
    GameManager::getInstance()->battleDamagePoint = enemyData->getMaxHp() - enemyData->getHp();
    GameManager::getInstance()->tapCount = playerInfo->getTapCount();
    GameManager::getInstance()->burstCount = playerInfo->getBurstCount();

    SoundManager::stopBGM();
    
    replaceScene();
}

/**
 *  画面遷移処理
 */
void BattleScene::replaceScene()
{
    Scene* scene = ResultScene::createScene();
    TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
    Director::getInstance()->replaceScene(trans);
}

/**
 *  タッチイベント有効化
 */
void BattleScene::touchOn()
{
//    listener = EventListenerTouchAllAtOnce::create();
//    listener->onTouchesBegan = AX_CALLBACK_2(BattleScene::onTouchesBegan, this);
//    listener->onTouchesMoved = AX_CALLBACK_2(BattleScene::onTouchesMoved, this);
//    listener->onTouchesEnded = AX_CALLBACK_2(BattleScene::onTouchesEnded, this);
//    listener->onTouchesCancelled = AX_CALLBACK_2(BattleScene::onTouchesCancelled, this);

    AXLOGD("touchOn-start");
    listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    listener->onTouchBegan = AX_CALLBACK_2(BattleScene::onTouchBegan, this);
    listener->onTouchMoved = AX_CALLBACK_2(BattleScene::onTouchMoved, this);
    listener->onTouchEnded = AX_CALLBACK_2(BattleScene::onTouchEnded, this);
    listener->onTouchCancelled = AX_CALLBACK_2(BattleScene::onTouchCancelled, this);

    this->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, this);
    AXLOGD("touchOn-end");
}

/**
 *  タッチイベント無効化
 */
void BattleScene::touchOff()
{
    if (listener)
    {
        this->getEventDispatcher()->removeEventListener(listener);
        listener = nullptr;
    }
}

/**
 *  タッチ開始処理
 *
 *  @param touch   touch
 *  @param event   event
 */
bool BattleScene::onTouchBegan(Touch* touch, Event *event){

    // ゲームエンドおよびカットインアニメーション時は処理しない
    if (gameEndFlg || burstCutInFlg) return true;

    // タッチ位置
    auto location = touch->getLocation();

    Constant::StringVector effectList;
    Constant::StringVector battleEffectImageList;
    float scale;
    int damage;             // 与えたダメージ
    int soundEffectNum;     // 効果音
    int hitSpriteNum;       // ヒットエフェクト
    AXLOGD("onTouchBegan-burstTime: {}", burstTime);
    AXLOGD("onTouchBegan-gameEndFlg: {}", gameEndFlg);
    if (burstTime == 0)
    {
        // 通常時
        effectList = Constant::EFFECT_LIST(Constant::SoundEffect::SoundNormal);
        battleEffectImageList = Constant::BATTLE_EFFECT_IMAGE_LIST(Constant::ImageEffect::ImageNormal);
        scale = 1.0f;
        damage = Constant::BASE_DAMAGE_NORMAL;
        soundEffectNum = GameRandom::next() % effectList.size();
        hitSpriteNum = GameRandom::next() % battleEffectImageList.size();
    }
    else
    {
        // バーストタイム中
        effectList = Constant::EFFECT_LIST(Constant::SoundEffect::SoundBurst);
        battleEffectImageList = Constant::BATTLE_EFFECT_IMAGE_LIST(Constant::ImageEffect::ImageBurst);
        scale = 1.0f;
        damage = Constant::BASE_DAMAGE_BURST;
        soundEffectNum =  GameRandom::next() % effectList.size();
        hitSpriteNum = GameRandom::next() % battleEffectImageList.size();
        
    }
//    Constant::StringVector battleEffectSubImageList =
//    Constant::BATTLE_EFFECT_IMAGE_LIST(Constant::ImageEffect::ImageBurstSub);
//    int hitSpriteSubNum = GameRandom::next() % battleEffectSubImageList.size();
//    Vec2 pos = location;
//    pos.add(Vec2(GameRandom::next() % 100 - 50, GameRandom::next() % 100 - 50));
//    Sprite* effectSubSprite = this->effectManager->effectPurifiedTwice(battleEffectSubImageList[hitSpriteSubNum], pos, scale, 0.05f);
//    
//    this->addChild(effectSubSprite, ZOrder::TouchEffect);
    

    
    // 効果音
    SoundManager::playSE(effectList[soundEffectNum]);
    
//    if (GameRandom::next() % 10 == 0)
//    {
//        Constant::StringVector list = Constant::VOICE_LIST(GameManager::getInstance()->getCharaSelect(),
//                                                           Constant::Voice::NormalAttack);
//        int num = GameRandom::next() % list.size();
//        SoundManager::playVoice(list[num]);
//    }
    
    // ヒットエフェクト生成
    Sprite* effectSprite = this->effectManager->effectPurified(battleEffectImageList[hitSpriteNum], location, scale);
    this->addChild(effectSprite, ZOrder::TouchEffect);
    
    // 敵のHPゲージ
    auto preHpPercentage = enemyData->getHpPercentage();
    auto afterHp = enemyData->getHp() - damage;
    afterHp = afterHp < 0 ? 0 : afterHp;
    enemyData->setHp(afterHp);
    auto enemyAct = ProgressFromTo::create(0.5, preHpPercentage, enemyData->getHpPercentage());
    enemyHpBar->runAction(enemyAct);
    AXLOGD("onTouchBegan-enemyHp:{} / {}%",enemyData->getHp(), enemyData->getHpPercentage());
    
    // プレイヤータップカウント
    playerInfo->incrementTapCount();
    
    // プレイヤーBPゲージ
    auto preBpPercentage = playerInfo->getBpPercentage();
    playerInfo->upBpGauge();
    auto afterBp = playerInfo->getBp();
    afterBp = afterBp > Constant::MAX_PLAYER_BP ? Constant::MAX_PLAYER_BP : afterBp;
    playerInfo->setBp(afterBp);
    auto playerAct = ProgressFromTo::create(0.5, preBpPercentage, playerInfo->getBpPercentage());
    playerBpBar->runAction(playerAct);
    AXLOGD("onTouchBegan-playerBp:{} / {}%",playerInfo->getBp(), playerInfo->getBpPercentage());
    
    // ダメージ値生成
    std::string damageStr = (burstTime > 0 ? "BURST!!" : "TAP!");
    auto damageNumSprite = Label::createWithBMFont(Constant::NORMAL_FONT(), damageStr);
    damageNumSprite->setPosition(effectSprite->getContentSize().width / 2, effectSprite->getContentSize().height / 2);
    damageNumSprite->setAlignment(TextHAlignment::CENTER);
    damageNumSprite->setAnchorPoint(Vec2(-0.5, -1));
    damageNumSprite->setScale(BM_FONT_SIZE64(24));
    if (burstTime > 0) damageNumSprite->setColor(Color3B::MAGENTA);
//    damageNumSprite->updateDisplayedColor(Color3B(100,200,255));
    effectSprite->addChild(damageNumSprite);
    
    // 敵のダメージエフェクト生成
    damageNumSprite->runAction(BattleActionCreator::attackToEnemy());
    nodeGrid->runAction(BattleActionCreator::damageToEnemy3());
    nodeGrid->setGrid(NULL);
    
//    AXLOGD("(onTouchesBegan) x:{}, y:{}", location.x, location.y);
    return true;
}

/**
 *  タッチ移動時処理
 *
 *  @param touch   touch
 *  @param event   event
 */
void BattleScene::onTouchMoved(Touch* touch, Event *event){
    
    // ゲームエンドおよびカットインアニメーション時は処理しない
    if (gameEndFlg || burstCutInFlg) return;
    
    auto location = touch->getLocation();
    
    //        Vec2 pos = this->convertTouchToNodeSpace(touch);
    //        this->touchEffectMotion->setPosition(pos);
    
//    AXLOGD("(onTouchesMoved) x:{}, y:{}", location.x, location.y);
    
    return;
}

/**
 *  タッチ終了時処理
 *
 *  @param touch   touch
 *  @param event   event
 */
void BattleScene::onTouchEnded(Touch* touch, Event *event){
    
    // ゲームエンドおよびカットインアニメーション時は処理しない
    if (gameEndFlg || burstCutInFlg) return;
    
    auto location = touch->getLocation();
    
//    AXLOGD("(onTouchesEnded) x:{}, y:{}", location.x, location.y);

    return;
}

/**
 *  タッチキャンセル時処理
 *
 *  @param touch   touch
 *  @param event   event
 */
void BattleScene::onTouchCancelled(Touch* touch, Event *event){

    // ゲームエンドおよびカットインアニメーション時は処理しない
    if (gameEndFlg || burstCutInFlg) return;
    
    auto location = touch->getLocation();

//    AXLOGD("(onTouchesEnded) x:{}, y:{}", location.x, location.y);

    return;
}

// ↓マルチタッチ用
///**
// *  タッチ開始処理
// *
// *  @param touches touches
// *  @param event   event
// */
//void BattleScene::onTouchesBegan(const std::vector<cocos2d::Touch *> &touches, cocos2d::Event *event){
////    std::vector<cocos2d::Touch*>::const_iterator iterator = touches.begin();
//    while (iterator != touches.end()) {
//
//        // タッチ位置
//        Touch* touch = (Touch*)(*iterator);
//        auto location = touch->getLocation();
//        
//        // 与えたダメージ
//        int damage = Constant::BASE_DAMAGE_NORMAL + GameRandom::next() % Constant::DAMAGE_RANK_UP_INCREMENT;
//
//        // 効果音
//        int num = GameRandom::next() % effectList.size();
//        SoundManager::playSE(effectList.at(num));
//
//        // ヒットエフェクト生成
//        num = GameRandom::next() % battleEffectImageList.size();
//        Sprite* effectSprite = this->effectManager->effectPurified(battleEffectImageList.at(num), location);
//        this->addChild(effectSprite, ZOrder::TouchEffect);
//        
//        // 敵のHPゲージ
//        auto preHpPercentage = enemyData->getHpPercentage();
//        auto afterHp = enemyData->getHp() - damage;
//        afterHp = afterHp < 0 ? 0 : afterHp;
//        enemyData->setHp(afterHp);
//        auto act = ProgressFromTo::create(0.5, preHpPercentage, enemyData->getHpPercentage());
//        enemyHpBar->runAction(act);
//        AXLOGD("act:{} / {}%",enemyData->getHp(), enemyData->getHpPercentage());
//
//        // ダメージエフェクト生成
//        auto damageNumSprite = Label::createWithBMFont(Constant::NORMAL_FONT(), StringUtils::toString(damage));
//        damageNumSprite->setPosition(effectSprite->getContentSize().width / 2, effectSprite->getContentSize().height / 2);
//        damageNumSprite->setAlignment(TextHAlignment::CENTER);
//        damageNumSprite->setAnchorPoint(Vec2(-0.5, -1));
//        damageNumSprite->setScale(BM_FONT_SIZE64(24));
//        effectSprite->addChild(damageNumSprite);
//
//        damageNumSprite->runAction(BattleActionCreator::attackToEnemy());
//        nodeGrid->runAction(BattleActionCreator::damageToEnemy2());
//
//        iterator++;
//        AXLOGD("(onTouchesBegan) x:{}, y:{}", location.x, location.y);
//    }
//    return;
//}
//
///**
// *  タッチ移動時処理
// *
// *  @param touches touches
// *  @param event   event
// */
//void BattleScene::onTouchesMoved(const std::vector<cocos2d::Touch *> &touches, cocos2d::Event *event){
//    
//    std::vector<cocos2d::Touch*>::const_iterator iterator = touches.begin();
//    while (iterator != touches.end()) {
//        Touch* touch = (Touch*)(*iterator);
//        auto location = touch->getLocation();
//
////        Vec2 pos = this->convertTouchToNodeSpace(touch);
////        this->touchEffectMotion->setPosition(pos);
//        
//        iterator++;
//        AXLOGD("(onTouchesMoved) x:{}, y:{}", location.x, location.y);
//    }
//    
//    return;
//}
//
///**
// *  タッチ終了時処理
// *
// *  @param touches touches
// *  @param event   event
// */
//void BattleScene::onTouchesEnded(const std::vector<cocos2d::Touch *> &touches, cocos2d::Event *event){
//    
//    std::vector<cocos2d::Touch*>::const_iterator iterator = touches.begin();
//    while (iterator != touches.end()) {
//        Touch* touch = (Touch*)(*iterator);
//        auto location = touch->getLocation();
//        
//        iterator++;
//        AXLOGD("(onTouchesEnded) x:{}, y:{}", location.x, location.y);
//    }
//    return;
//}
//
///**
// *  タッチキャンセル時処理
// *
// *  @param touches touches
// *  @param event   event
// */
////void BattleScene::onTouchesCancelled(const std::vector<cocos2d::Touch *> &touches, cocos2d::Event *event){
////    
////    std::vector<cocos2d::Touch*>::const_iterator iterator = touches.begin();
////    while (iterator != touches.end()) {
////        Touch* touch = (Touch*)(*iterator);
////        auto location = touch->getLocation();
////        
////        iterator++;
////        AXLOGD("(onTouchesEnded) x:{}, y:{}", location.x, location.y);
////    }
////    return;
////}
