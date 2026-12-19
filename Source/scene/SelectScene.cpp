#include "scene/SelectScene.h"
#include "scene/MenuScene.h"
#include "scene/BattleScene.h"
#include "core/Constant.h"
#include "core/GameManager.h"
#include "core/GameRandom.h"
#include "factory/CharacterCreator.h"
#include "resources/SoundManager.h"
#include "factory/TextCreator.h"
#include "resources/UserDataStore.h"
#include "ui/CcbLayout.h"

Scene* SelectScene::createScene()
{
    auto scene = Scene::create();
    scene->addChild(SelectScene::create());
    return scene;
}

bool SelectScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    buildLayout();

    // BGM
    SoundManager::playBGM("bgm_select", true);

    // SE
    SoundManager::preloadSE("se_select");

    // Voice（全キャラクター読み込む）
    for (int idx = Constant::CharaSelectStart; idx <= Constant::CharaSelectEnd; idx++)
    {
        Constant::StringVector list = Constant::VOICE_LIST((Constant::CharaSelect)idx,
                                                           Constant::Voice::Ready);
        for (const auto& voice : list)
        {
            SoundManager::preloadVoice(voice);
        }
    }

    // 項目初期値
    GameManager::getInstance()->setBattleMode(BattleModeNormal);
    if (!GameManager::getInstance()->getCharaSelect())
    {
        GameManager::getInstance()->setCharaSelect(Constant::Conoha);
    }
    // 情報表示
    displayInfo();

    return true;
}

/**
 *  画面レイアウト（旧 SelectScene.ccbi）
 */
void SelectScene::buildLayout()
{
    setContentSize(Director::getInstance()->getWinSize());
    setPosition(Vec2(-10.0f, 0.0f));

    CcbLayout::addSprite(this, "select_bg.png", 53.0f, 50.0f);

    // ランキング（GAMERS）ボタンはブラウザ版では提供しないため配置しない
    CcbLayout::addButton(this, "Boss", CcbLayout::menuButton(18.0f, 1.3f), Size(72, 72),
                         40.625f, 19.0323f, [this]() { tappedBossButton(); });
    CcbLayout::addButton(this, "Battle", CcbLayout::menuButton(18.0f, 1.3f), Size(72, 72),
                         16.25f, 19.0323f, [this]() { tappedBattleButton(); });
    CcbLayout::addButton(this, "Change",
                         CcbLayout::wideButton("Verdana-Bold", 18.0f, Vec2(0.35f, 0.4f), Color3B(64, 120, 121)),
                         Size(120, 32), 26.4455f, 66.4686f, [this]() { tappedChangeButton(); });
    CcbLayout::addSprite(this, "icon_white-cat.png", 16.25f, 20.6f, 0.8f);
    CcbLayout::addSprite(this, "icon_sharp-smile.png", 40.625f, 20.6452f, 0.8f);
    CcbLayout::addSprite(this, "icon_cycle.png", 13.125f, 66.6129f, 0.5f);
    CcbLayout::addButton(this, "Menu", CcbLayout::menuButton(18.0f, 1.3f), Size(72, 72),
                         89.6875f, 19.0323f, [this]() { tappedMenuButton(); });
    CcbLayout::addSprite(this, "icon_envelope.png", 89.6875f, 20.4839f);
}

void SelectScene::displayInfo()
{
    Size visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    // メニュー表示
    Sprite* windowSprite = Sprite::createWithSpriteFrameName("menu_window.png");
    windowSprite->setPosition(Vec2(origin.x + visibleSize.width / 2,
                                    origin.y + visibleSize.height * 45 / 100));
    windowSprite->setScale(windowSprite->getScale(),
                           windowSprite->getScale() * 34 / 100);
    addChild(windowSprite, ZOrder::Menu);
    
    // キャラクター表示
    Constant::StringVector personaList = Constant::PERSONA_IMAGE_LIST(Constant::ImagePersona::PersonaSelect);
    int num = GameManager::getInstance()->getCharaSelect();
    std::string personaFileName = StringUtils::format("%s.png", personaList[num].c_str());
    charaPos = Vec2(origin.x + visibleSize.width * 2 / 3,
                           origin.y + visibleSize.height * 65 / 100);
    
    CharacterCreator* creator = new CharacterCreator();
    creator->init(CharacterScale::HARF);
    Sprite* character = creator->create(personaFileName, charaPos);
    character->setTag(Tag::Character);
    this->addChild(character, ZOrder::Persona);
    
    // ランク表示
    auto store = UserDataStore::getInstance();
    RankMap rankList = store->getRankList()[0];
    std::string key = Constant::charaKey(GameManager::getInstance()->getCharaSelect());
    std::string rank = rankList[key];
    
    float labelWidth = origin.x + visibleSize.width * 1 / 10;
    float relativeLabelHeight;
    Label* resultLabel;
    Vec2 point;
    
    relativeLabelHeight = 8.8f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    std::string charaName = Constant::charaName(GameManager::getInstance()->getCharaSelect());
    resultLabel = TextCreator::create(charaName + "のランク", point);
    resultLabel->setTag(Tag::RankStr);
    this->addChild(resultLabel, ZOrder::Font);
    
    relativeLabelHeight -= 1.0f;
    point = Vec2(origin.x + visibleSize.width * 5 / 20,
                  origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create(rank, point, Constant::LARGE_FONT());
    resultLabel->setScale(BM_FONT_SIZE64(32));
    resultLabel->setAnchorPoint(Vec2(0.5f, 0.5f));
    resultLabel->setTag(Tag::Rank);
    this->addChild(resultLabel, ZOrder::Font);
    
    // 総合戦績表示
    relativeLabelHeight = 5.5f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("総合戦績 ", point);
    resultLabel->setColor(Color3B(113, 212, 255));
    this->addChild(resultLabel, ZOrder::Font);
    
    labelWidth = origin.x + visibleSize.width * 15 / 100;
    
    relativeLabelHeight -= .4f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("バトル回数: " + std::to_string(store->getBattleCount()) + " 回", point);
    this->addChild(resultLabel, ZOrder::Font);
    
    relativeLabelHeight -= .4f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("トータルランク: " + std::to_string(store->getTotalRank()), point);
    this->addChild(resultLabel, ZOrder::Font);
    
    relativeLabelHeight -= .4f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("トータルタップ: " + std::to_string(store->getTotalTap()) + " 回", point);
    this->addChild(resultLabel, ZOrder::Font);
    
    relativeLabelHeight -= .4f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("トータルバースト: " + std::to_string(store->getTotalBurst()) + " 回", point);
    this->addChild(resultLabel, ZOrder::Font);
    
    relativeLabelHeight -= .4f;
    point = Vec2(labelWidth, origin.y + visibleSize.height * relativeLabelHeight / 10);
    resultLabel = TextCreator::create("トータルスコア: " + std::to_string(store->getTotalScore()) + " pt", point);
    this->addChild(resultLabel, ZOrder::Font);
}

void SelectScene::changeCharacter()
{
    // 音声
    SoundManager::playSE("se_select");
    Constant::StringVector list = Constant::VOICE_LIST(GameManager::getInstance()->getCharaSelect(),
                                                       Constant::Voice::Select);
    int num = GameRandom::next() % list.size();
    SoundManager::playVoice(list[num]);

    // 切り替えアニメーション
    Sprite* character = (Sprite*)this->getChildByTag(Tag::Character);
    float marginX = character->getContentSize().width;
    float x = charaPos.x;
    float y = charaPos.y;
    character->runAction(
                     Sequence::create(
                                      MoveTo::create(0.2f, Vec2(-marginX, y)),
                                      CallFunc::create([character, x, y, marginX](){
                                          // キャラクタ切り替え
                                          Constant::StringVector personaList = Constant::PERSONA_IMAGE_LIST(Constant::ImagePersona::PersonaSelect);
                                          int num = GameManager::getInstance()->getCharaSelect();
                                          std::string personaFileName = StringUtils::format("%s.png", personaList[num].c_str());
                                          CharacterCreator* creator = new CharacterCreator();
                                          creator->init(CharacterScale::HARF);
                                          creator->change(character, personaFileName);
                                          character->setPosition(Vec2(x+marginX,y));
                                        }
                                      ),
                                      MoveTo::create(0.2f, Vec2(x, y)),
                                      nullptr
                                      )
                     );

    // ランクネーム切り替え
    Label* label;
    std::string charaName = Constant::charaName(GameManager::getInstance()->getCharaSelect());
    label = (Label*)this->getChildByTag(Tag::RankStr);
    label->setString(charaName + "のランク");
    
    // ランク切り替え
    auto store = UserDataStore::getInstance();
    RankMap rankList = store->getRankList()[0];
    std::string key = Constant::charaKey(GameManager::getInstance()->getCharaSelect());
    std::string rank = rankList[key];

    label = (Label*)this->getChildByTag(Tag::Rank);
    label->setString(rank);
}

void SelectScene::tappedChangeButton()
{
    AXLOGD("tappedChangeButton");

    if (GameManager::getInstance()->isCharaSelectConoha())
    {
        GameManager::getInstance()->setCharaSelect(Constant::Anzu);
    }
    else
    {
        GameManager::getInstance()->setCharaSelect(Constant::Conoha);
    }

    changeCharacter();
}

void SelectScene::tappedBattleButton()
{
    AXLOGD("tappedBattleButton");
    GameManager::getInstance()->setBattleMode(BattleModeNormal);
    
    // バトルランク設定（選択キャラ）
    auto store = UserDataStore::getInstance();
    RankMap rankList = store->getRankList()[0];
    std::string key = Constant::charaKey(GameManager::getInstance()->getCharaSelect());
    int battleRank = std::stoi(rankList[key]);
    GameManager::getInstance()->setBattleRank(battleRank);
    
    // 音声
    Constant::StringVector list = Constant::VOICE_LIST(GameManager::getInstance()->getCharaSelect(),
                                                       Constant::Voice::Ready);
    int num = GameRandom::next() % list.size();
    
    SoundManager::playSE("se_select");
    SoundManager::playVoice(list[num]);
    SoundManager::stopBGM();
    
    Scene* scene = BattleScene::createScene();
    TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
    Director::getInstance()->replaceScene(trans);
}

void SelectScene::tappedBossButton()
{
    AXLOGD("tappedBossButton");
    GameManager::getInstance()->setBattleMode(BattleModeBoss);
    
    // バトルランク設定（合計値）
    auto store = UserDataStore::getInstance();
    RankMap rankList = store->getRankList()[0];
    int battleRank = 0;
    for (int idx = Constant::CharaSelectStart; idx <= Constant::CharaSelectEnd; idx++)
    {
        std::string key = Constant::charaKey((Constant::CharaSelect)idx);
        battleRank += std::stoi(rankList[key]);
    }
    GameManager::getInstance()->setBattleRank(battleRank);

    // 音声
    SoundManager::playSE("se_select");
    for (int idx = Constant::CharaSelectStart; idx <= Constant::CharaSelectEnd; idx++)
    {
        Constant::StringVector list = Constant::VOICE_LIST((Constant::CharaSelect)idx,
                                                           Constant::Voice::Ready);
        int num = GameRandom::next() % list.size();
        SoundManager::playVoice(list[num]);
    }
    SoundManager::stopBGM();
    
    Scene* scene = BattleScene::createScene();
    TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
    Director::getInstance()->replaceScene(trans);
}

void SelectScene::tappedMenuButton()
{
    AXLOGD("tappedMenuButton");
    
    SoundManager::playSE("se_select");
    
        Scene* scene = MenuScene::createScene();
        TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
        Director::getInstance()->replaceScene(trans);
}
