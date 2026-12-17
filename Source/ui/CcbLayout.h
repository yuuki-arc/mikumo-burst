#ifndef __mikumoburst__CcbLayout__
#define __mikumoburst__CcbLayout__

#include <functional>
#include <string>
#include "axmol.h"
#include "GUI/ControlExtension/ControlExtensions.h"

/**
 *  旧 CocosBuilder (.ccbi) で組んでいた画面レイアウトをコードで再現するためのヘルパー。
 *  座標は .ccbi と同じく親ノードのサイズに対するパーセント指定。
 */
namespace CcbLayout
{
    /// ボタンの見た目（.ccbi の CCControlButton プロパティに対応）
    struct ButtonStyle
    {
        std::string fontName;
        float fontSize;
        ax::Vec2 labelAnchorPoint;
        std::string bgNormal;
        std::string bgHighlighted;
        ax::Color3B titleNormal;
        ax::Color3B titleHighlighted;
        bool zoomOnTouchDown;
    };

    /// 画面下部の丸いメニューボタン（menu_button_off/on）
    ButtonStyle menuButton(float fontSize, float labelAnchorY,
                           const ax::Color3B& highlighted = ax::Color3B(254, 255, 255));
    /// 横長のボタン（freebu32_4/2）
    ButtonStyle wideButton(const std::string& fontName, float fontSize, const ax::Vec2& labelAnchorPoint,
                           const ax::Color3B& normal);
    /// 押せない横長のボタン（freebu32_7）
    ButtonStyle disabledWideButton(float fontSize);

    /// 親ノードのサイズに対するパーセント座標
    ax::Vec2 percent(ax::Node* parent, float px, float py);

    /// 画像を配置する
    ax::Sprite* addSprite(ax::Node* parent, const std::string& file, float px, float py, float scale = 1.0f);

    /// ボタンを配置する（タップ時に onTap を呼ぶ）
    ax::extension::ControlButton* addButton(ax::Node* parent,
                                            const std::string& title,
                                            const ButtonStyle& style,
                                            const ax::Size& preferredSize,
                                            float px,
                                            float py,
                                            std::function<void()> onTap);
}

#endif /* defined(__mikumoburst__CcbLayout__) */
