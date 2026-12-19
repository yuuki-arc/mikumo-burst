#include "ui/CcbLayout.h"

USING_NS_AX;
using namespace ax::extension;

namespace
{
    /// ブラウザではフォントが無い場合に備えて日本語フォントを後ろに並べる（CSS の font-family として渡される）
    std::string systemFontName(const std::string& fontName)
    {
#if AX_TARGET_PLATFORM == AX_PLATFORM_WASM
        return fontName + ", \"Hiragino Sans\", \"Hiragino Kaku Gothic ProN\", Meiryo, \"Noto Sans JP\", sans-serif";
#else
        return fontName;
#endif
    }

    /// ControlButton のタップを std::function に中継する
    class ButtonCallback : public Object
    {
    public:
        explicit ButtonCallback(std::function<void()> fn) : _fn(std::move(fn)) {}
        void onTap(Object*, Control::EventType)
        {
            if (_fn) _fn();
        }
    private:
        std::function<void()> _fn;
    };
}

namespace CcbLayout
{
    ButtonStyle menuButton(float fontSize, float labelAnchorY, const Color3B& highlighted)
    {
        return ButtonStyle{
            "Verdana", fontSize, Vec2(0.5f, labelAnchorY),
            "menu_button_off.png", "menu_button_on.png",
            Color3B(0, 65, 66), highlighted, true};
    }

    ButtonStyle wideButton(const std::string& fontName, float fontSize, const Vec2& labelAnchorPoint, const Color3B& normal)
    {
        return ButtonStyle{
            fontName, fontSize, labelAnchorPoint,
            "freebu32_4.png", "freebu32_2.png",
            normal, Color3B(254, 255, 255), true};
    }

    ButtonStyle disabledWideButton(float fontSize)
    {
        return ButtonStyle{
            "Verdana-Bold", fontSize, Vec2(0.4f, 0.45f),
            "freebu32_7.png", "freebu32_7.png",
            Color3B(0, 0, 0), Color3B(121, 121, 121), false};
    }

    Vec2 percent(Node* parent, float px, float py)
    {
        const Size& size = parent->getContentSize();
        return Vec2(size.width * px / 100.0f, size.height * py / 100.0f);
    }

    Sprite* addSprite(Node* parent, const std::string& file, float px, float py, float scale)
    {
        auto sprite = Sprite::create(file);
        sprite->setPosition(percent(parent, px, py));
        sprite->setScale(scale);
        parent->addChild(sprite);
        return sprite;
    }

    ControlButton* addButton(Node* parent,
                             const std::string& title,
                             const ButtonStyle& style,
                             const Size& preferredSize,
                             float px,
                             float py,
                             std::function<void()> onTap)
    {
        auto label = Label::createWithSystemFont(title, systemFontName(style.fontName), style.fontSize);
        auto background = ui::Scale9Sprite::create(style.bgNormal);
        auto button = ControlButton::create(label, background);

        button->setBackgroundSpriteForState(ui::Scale9Sprite::create(style.bgHighlighted),
                                            Control::State::HIGH_LIGHTED);
        button->setBackgroundSpriteForState(ui::Scale9Sprite::create(style.bgNormal),
                                            Control::State::DISABLED);
        button->setTitleColorForState(style.titleNormal, Control::State::NORMAL);
        button->setTitleColorForState(style.titleHighlighted, Control::State::HIGH_LIGHTED);
        button->setTitleColorForState(style.titleNormal, Control::State::DISABLED);
        button->setPreferredSize(preferredSize);
        // CocosBuilder の labelAnchorPoint は元環境（iOS の Verdana など）のラベルの高さを前提にしている。
        // ブラウザではシステムフォントのラベルが低くなり、ラベルが中央寄りにずれてアイコンに重なるため、
        // 元の高さ（フォントサイズ×1.215）で計算した中心位置になるようアンカーを補正する。
        Vec2 anchor = style.labelAnchorPoint;
        float labelHeight = label->getContentSize().height;
        if (labelHeight > 0.0f)
        {
            float originalHeight = style.fontSize * 1.215f;
            anchor.y = 0.5f + (anchor.y - 0.5f) * originalHeight / labelHeight;
        }
        button->setLabelAnchorPoint(anchor);
        button->setZoomOnTouchDown(style.zoomOnTouchDown);
        button->setPosition(percent(parent, px, py));

        if (onTap)
        {
            auto callback = new ButtonCallback(std::move(onTap));
            // ボタンの寿命に合わせて解放されるよう UserObject に保持させる
            button->setUserObject(callback);
            callback->release();
            button->addTargetWithActionForControlEvents(
                callback, static_cast<Control::Handler>(&ButtonCallback::onTap),
                Control::EventType::TOUCH_UP_INSIDE);
        }

        parent->addChild(button);
        return button;
    }
}
