#include "scene/ResultScene.h"
#include "scene/SelectScene.h"
#include "core/Constant.h"
#include "core/GameManager.h"
#include "resources/SoundManager.h"
#include "factory/TextCreator.h"
#include "resources/UserDataStore.h"
#include "tools/NativeLauncher.h"
#include "ui/CcbLayout.h"

ResultScene::ResultScene()
: battleRank(0)
, tapCount(0)
, burstCount(0)
, score(0)
{
}

ResultScene::~ResultScene()
{
}

Scene* ResultScene::createScene()
{
    auto scene = Scene::create();
    scene->addChild(ResultScene::create());
    return scene;
}

bool ResultScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    buildLayout();

    // BGM
    SoundManager::playBGM("bgm_result", true);

    // SE
    SoundManager::preloadSE("se_select");

    // データ取得
    StringMapVector charaRankList = UserDataStore::getInstance()->getRankList();
    this->battleRank = GameManager::getInstance()->getBattleRank();
    this->tapCount = GameManager::getInstance()->tapCount;
    this->burstCount = GameManager::getInstance()->burstCount;
    this->score = GameManager::getInstance()->battleDamagePoint * 10 +
                  tapCount * 10 +
                  burstCount * 1000;

    // データ保存（アプリ内）
    saveData(charaRankList, this->battleRank, this->tapCount, this->burstCount, this->score);

    // スコア表示
    displayInfo(charaRankList, this->battleRank, this->tapCount, this->burstCount, this->score);

    return true;
}

/**
 *  画面レイアウト（旧 ResultScene.ccbi）
 *  「MoreGames」（広告一覧）はブラウザ版では提供しないため配置しない
 */
void ResultScene::buildLayout()
{
    setContentSize(Director::getInstance()->getWinSize());
    setPosition(Vec2(-10.0f, 0.0f));

    CcbLayout::addSprite(this, "result_bg.png", 53.0f, 50.0f);
    CcbLayout::addButton(this, "Next", CcbLayout::menuButton(18.0f, 1.3f, Color3B::WHITE), Size(72, 72),
                         89.7f, 19.0f, [this]() { tappedSelectButton(); });
    CcbLayout::addButton(this, "Tweet", CcbLayout::menuButton(18.0f, 1.3f, Color3B::WHITE), Size(72, 72),
                         28.4f, 19.0f, [this]() { tappedSocialButton(); });
    CcbLayout::addSprite(this, "icon_wooden-door.png", 89.7f, 20.5f, 0.8f);
    CcbLayout::addSprite(this, "icon_twitter.png", 28.4f, 20.4839f, 0.8f);
}

void ResultScene::saveData(StringMapVector charaRankList, int battleRank, int tapCount, int burstCount, int score)
{
    auto store = UserDataStore::getInstance();
    
    // バトル回数
    store->setBattleCount(store->getBattleCount() + 1);
    
    // キャラクターランク
    int charaRank;
    if (GameManager::getInstance()->isBattleModeNormal())
    {
        // 通常バトル時のみランクアップする
        std::string charaRankKey = Constant::charaKey(GameManager::getInstance()->getCharaSelect());
        charaRank = std::stoi(charaRankList[0][charaRankKey]);
        if (charaRank < Constant::LIMIT_RANK)
        {
            charaRankList[0][charaRankKey] = std::to_string(charaRank + 1);
        }
    }
    store->setRankList(charaRankList);
    
    // トータルランク
    int totalRank = 0;
    for (int idx = Constant::CharaSelectStart; idx <= Constant::CharaSelectEnd; idx++)
    {
        std::string totalRankKey = Constant::charaKey((Constant::CharaSelect)idx);
        totalRank += std::stoi(charaRankList[0][totalRankKey]);
    }
    store->setTotalRank(totalRank);
    
    // トータルタップ
    store->setTotalTap(store->getTotalTap() + tapCount);
    
    // トータルバースト
    store->setTotalBurst(store->getTotalBurst() + burstCount);

    // トータルスコア
    int totalScore = store->getTotalScore() + score;
    if (totalScore > Constant::LIMIT_SCORE)
    {
        totalScore = Constant::LIMIT_SCORE;
    }
    store->setTotalScore(totalScore);
};

void ResultScene::displayInfo(StringMapVector charaRankList, int battleRank, int tapCount, int burstCount, int score)
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // メニュー表示
    Sprite* windowSprite = Sprite::createWithSpriteFrameName("menu_window.png");
    windowSprite->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                    origin.y + visibleSize.height * 56 / 100));
    windowSprite->setScale(windowSprite->getScale(),
                           windowSprite->getScale() * 4 / 10);
    addChild(windowSprite, ZOrder::Menu);

    // スコア表示
    float labelWidth = origin.x + visibleSize.width * 1 / 10;
    float relativeLabelHeight;
    Label* resultLabel;
    Vec2 point;
    
    relativeLabelHeight = 7.9f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("BATTLE RESULT", point, Constant::LARGE_FONT());
    resultLabel->setScale(BM_FONT_SIZE64(16));
    this->addChild(resultLabel, ZOrder::Font);

    std::string rankStr;
    if (GameManager::getInstance()->isBattleModeNormal())
    {
        // 通常バトル時はキャラクターランクを表示
        std::string charaName = Constant::charaName(GameManager::getInstance()->getCharaSelect());
        std::string key = Constant::charaKey(GameManager::getInstance()->getCharaSelect());
        std::string charaRank = charaRankList[0][key];
        rankStr = charaName + "のランク: " + charaRank;
    }
    else
    {
        rankStr = "トータルランク: " + std::to_string(battleRank);
    }
    relativeLabelHeight = 6.5f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create(rankStr, point);
    resultLabel->setScale(BM_FONT_SIZE64(20));
    this->addChild(resultLabel, ZOrder::Font);

    relativeLabelHeight -= .7f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("タップ: " + std::to_string(tapCount) + " 回", point);
    resultLabel->setScale(BM_FONT_SIZE64(20));
    this->addChild(resultLabel, ZOrder::Font);
    
    relativeLabelHeight -= .4f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("バースト: " + std::to_string(burstCount) + " 回", point);
    resultLabel->setScale(BM_FONT_SIZE64(20));
    this->addChild(resultLabel, ZOrder::Font);

    relativeLabelHeight -= .7f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("スコア: " + std::to_string(score) + " pt", point);
    resultLabel->setScale(BM_FONT_SIZE64(20));
    this->addChild(resultLabel, ZOrder::Font);
    
};


void ResultScene::tappedSocialButton()
{
    AXLOGD("tappedSocialButton");
    SoundManager::playSE("se_select");

    //ツイート画面呼び出し
    
    //ツイートテンプレート登録
    std::string strSrc = Constant::TWEET_TEXT_TEMPLATE();
    
    std::string strDest = StringUtils::format(strSrc.c_str(),
                                              Constant::charaName(GameManager::getInstance()->getCharaSelect()),
                                              this->battleRank,
                                              this->tapCount,
                                              this->burstCount,
                                              this->score
                                              );

    NativeLauncher::openTweetDialog(strDest.c_str());
}

void ResultScene::tappedSelectButton()
{
    AXLOGD("tappedSelectButton");
    SoundManager::playSE("se_select");

    Scene* scene = SelectScene::createScene();
    TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
    Director::getInstance()->replaceScene(trans);
}
