#include "AppDelegate.h"
#include "audio/AudioEngine.h"

#include "core/GameManager.h"
#include "resources/SoundManager.h"
#include "resources/UserDataStore.h"
#include "scene/TitleScene.h"

#if defined(__EMSCRIPTEN__)
#    include <emscripten/emscripten.h>
#endif

USING_NS_AX;

namespace
{
    // ゲームのベースサイズ（縦画面）
    const Size designSize = Size(320, 480);
    // 画像素材のサイズ（旧 resources-iphonehd）
    const Size resourceSize = Size(640, 960);
}

AppDelegate::AppDelegate() {}

AppDelegate::~AppDelegate() {}

void AppDelegate::initGfxContextAttrs()
{
    // red,green,blue,alpha,depth,stencil,multisamplesCount
    GfxContextAttrs gfxContextAttrs = {8, 8, 8, 8, 24, 8, 0};
    RenderView::setGfxContextAttrs(gfxContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching()
{
    auto director = Director::getInstance();
    auto renderView = director->getRenderView();
    if (!renderView)
    {
#if AX_TARGET_PLATFORM == AX_PLATFORM_WASM
        // ブラウザでは素材と同じ解像度で描画し、表示サイズは HTML 側で画面に合わせる
        renderView = RenderViewImpl::createWithRect(
            "みくもバースト！", Rect(0, 0, resourceSize.width, resourceSize.height));
#elif (AX_TARGET_PLATFORM != AX_PLATFORM_ANDROID) && (AX_TARGET_PLATFORM != AX_PLATFORM_IOS)
        // PC では素材サイズの 3/4 のウィンドウで開く
        renderView = RenderViewImpl::createWithRect(
            "みくもバースト！", Rect(0, 0, resourceSize.width * 3 / 4, resourceSize.height * 3 / 4));
#else
        renderView = RenderViewImpl::create("みくもバースト！");
#endif
        director->setRenderView(renderView);
    }

    std::vector<std::string> searchPaths;
    searchPaths.push_back("font");
    FileUtils::getInstance()->setSearchPaths(searchPaths);
    GameManager::getInstance()->screenMode = ScreenModeHd;

    const float scaleW = resourceSize.width / designSize.width;
    const float scaleH = resourceSize.height / designSize.height;

    // 縦(Portrait)の場合
    const ResolutionPolicy policy = scaleW > scaleH ? ResolutionPolicy::FIXED_HEIGHT : ResolutionPolicy::FIXED_WIDTH;

    director->setContentScaleFactor(resourceSize.width / designSize.width);
    renderView->setDesignResolutionSize(designSize.width, designSize.height, policy);

    // set FPS. the default value is 1.0/60 if you don't call this
    director->setAnimationInterval(1.0f / 60);

    // 音楽設定
    SoundManager::setVolume(0.3f, 1.0f);

    // テクスチャアトラスを読み込む
    SpriteFrameCache* frameCache = SpriteFrameCache::getInstance();
    frameCache->addSpriteFramesWithFile("bg/bg.plist");

    // ゲームデータが存在するか判定し、存在しない場合は初期セットアップを行う
    if (!UserDataStore::getInstance()->isDataStored())
    {
        AXLOGD("appdelegate: datastore-NG");
        UserDataStore::getInstance()->setupData();
    }

#if defined(__EMSCRIPTEN__)
    // ブラウザ版は「タップしてスタート」が押されるまで空の画面で待ち、
    // 押されたら mikumo_start() でタイトル画面を始める（演出と BGM を頭から見せるため）
    director->runWithScene(Scene::create());
#else
    // タイトル画面を生成する
    director->runWithScene(TitleScene::createScene());
#endif

    return true;
}

// This function will be called when the app is inactive. When comes a phone call,it's be invoked too
void AppDelegate::applicationDidEnterBackground()
{
    Director::getInstance()->stopAnimation();
    AudioEngine::pauseAll();
}

// this function will be called when the app is active again
void AppDelegate::applicationWillEnterForeground()
{
    Director::getInstance()->startAnimation();
    AudioEngine::resumeAll();
}

#if defined(__EMSCRIPTEN__)
extern "C" EMSCRIPTEN_KEEPALIVE void mikumo_start()
{
    static bool started = false;
    if (started)
    {
        return;
    }
    started = true;
    Director::getInstance()->replaceScene(TitleScene::createScene());
}
#endif
