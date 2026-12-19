#include "scene/TitleScene.h"
#include "scene/SelectScene.h"
#include "resources/SoundManager.h"
#include "ui/CcbLayout.h"

Scene* TitleScene::createScene()
{
    auto scene = Scene::create();
    scene->addChild(TitleScene::create());
    return scene;
}

bool TitleScene::init()
{
    AXLOGD("TitleScene::init");
    if (!Layer::init())
    {
        return false;
    }

    buildLayout();

    Size screenSize = Director::getInstance()->getWinSize();

    // BGM
    SoundManager::playBGM("bgm_title");

    // SE
    SoundManager::preloadSE("se_select");

    // エフェクト
    ParticleSystemQuad* particle1 = ParticleSystemQuad::create("particle/title_particle1.plist");
    particle1->setPosition(Vec2(screenSize.width * 14 / 40, screenSize.height * 13 / 40));
    // 元データは寿命 0.19±10 秒で、乱数しだいで寿命が 0 以下になり光が出ないことがあるため、
    // 必ず 1〜9 秒の寿命で光るようにする
    particle1->setLife(5.0f);
    particle1->setLifeVar(4.0f);
    this->addChild(particle1);
    ParticleSystemQuad* particle2 = ParticleSystemQuad::create("particle/title_particle2.plist");
    particle2->setPosition(Vec2(screenSize.width / 2, screenSize.height / 2));
    this->addChild(particle2);

    return true;
}

/**
 *  画面レイアウト（旧 TitleScene.ccbi）
 */
void TitleScene::buildLayout()
{
    setContentSize(Director::getInstance()->getWinSize());

    CcbLayout::addSprite(this, "title_bg.png", 49.6875f, 50.0f);

    Size size = getContentSize();
    CcbLayout::ButtonStyle style{"Helvetica", 36.0f, Vec2(0.5f, 0.5f),
                                 "freebu32_4.png", "freebu32_2.png",
                                 Color3B::WHITE, Color3B::WHITE, true};
    CcbLayout::addButton(this, "START", style, Size(size.width * 0.8f, size.height * 0.1f),
                         50.324f, 20.3197f, [this]() { tappedStartButton(); });

    CcbLayout::addSprite(this, "title_logo.png", 49.6942f, 72.6922f, 0.5f);
}

void TitleScene::tappedStartButton()
{
    AXLOGD("tappedStartButton");
    SoundManager::playSE("se_select");

    // テクスチャアトラスを読み込む
    SpriteFrameCache* frameCache = SpriteFrameCache::getInstance();
    frameCache->addSpriteFramesWithFile("character/enemy2/enemy2.plist");
    frameCache->addSpriteFramesWithFile("character/persona2/persona2.plist");
    frameCache->addSpriteFramesWithFile("misc/misc.plist");
    frameCache->addSpriteFramesWithFile("effect/battleEffectB0.plist");

    Scene* scene = SelectScene::createScene();
    TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
    Director::getInstance()->replaceScene(trans);
}
