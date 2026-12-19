#include "scene/MenuScene.h"
#include "scene/SelectScene.h"
#include "core/Constant.h"
#include "resources/SoundManager.h"
#include "tools/NativeLauncher.h"
#include "ui/CcbLayout.h"

Scene* MenuScene::createScene()
{
    auto scene = Scene::create();
    scene->addChild(MenuScene::create());
    return scene;
}

bool MenuScene::init()
{
    if (!Layer::init())
    {
        return false;
    }

    buildLayout();

    // SE
    SoundManager::preloadSE("se_select");

    return true;
}

/**
 *  画面レイアウト（旧 SelectSubScene.ccbi）
 *  「レビューを書く」はアプリストア用のためブラウザ版では配置しない。
 *  「ライセンス」は元から非表示、「ギャラリー」「ストーリー」は元から押せないボタン。
 */
void MenuScene::buildLayout()
{
    setContentSize(Director::getInstance()->getWinSize());
    setPosition(Vec2(-10.0f, 0.0f));

    CcbLayout::addSprite(this, "select_bg.png", 53.0f, 50.0f);
    CcbLayout::addButton(this, "Back", CcbLayout::menuButton(18.0f, 1.3f), Size(72, 72),
                         89.7f, 18.9785f, [this]() { tappedBackButton(); });
    CcbLayout::addButton(this, "お知らせ",
                         CcbLayout::wideButton("Verdana-Bold", 24.0f, Vec2(0.4f, 0.45f), Color3B(64, 120, 121)),
                         Size(262.5f, 50), 53.125f, 79.0323f, [this]() { tappedInformationButton(); });
    CcbLayout::addSprite(this, "icon_wooden-door.png", 89.7f, 20.5f, 0.8f);
    CcbLayout::addSprite(this, "icon_open-book.png", 22.8f, 79.0323f, 0.8f);
    CcbLayout::addButton(this, "ギャラリー", CcbLayout::disabledWideButton(24.0f), Size(262.5f, 50),
                         53.125f, 49.8925f, nullptr);
    CcbLayout::addButton(this, "ストーリー", CcbLayout::disabledWideButton(24.0f), Size(262.5f, 50),
                         53.125f, 35.3226f, nullptr);
    CcbLayout::addSprite(this, "icon_scroll-unfurled.png", 22.8f, 35.3f, 0.8f);
    CcbLayout::addSprite(this, "icon_jigsaw-piece.png", 22.8f, 49.9f, 0.8f);
}

void MenuScene::tappedInformationButton()
{
    AXLOGD("tappedInformationButton");
    SoundManager::playSE("se_select");
    // お知らせサイトに遷移
    NativeLauncher::openUrl("https://yuukiar.co/apps/mikumo-burst/");
}

void MenuScene::tappedBackButton()
{
    AXLOGD("tappedBackButton");
    SoundManager::playSE("se_select");

    Scene* scene = SelectScene::createScene();
    TransitionCrossFade* trans = TransitionCrossFade::create(0.5, scene);
    Director::getInstance()->replaceScene(trans);
}
