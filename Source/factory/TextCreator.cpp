#include "factory/TextCreator.h"
#include "core/Constant.h"
#include "core/GameManager.h"


USING_NS_AX;

TextCreator::TextCreator()
{
    
}

TextCreator::~TextCreator()
{
    
}

Label* TextCreator::create(const std::string text, Vec2 point)
{
    auto label = TextCreator::create(text, point, Constant::NORMAL_FONT());
    
    return label;
}

Label* TextCreator::create(const std::string text, Vec2 point, const std::string fontName)
{
    auto label = Label::createWithBMFont(fontName, text);
    label->setAnchorPoint(Vec2(0, 0.5));
    label->setScale(BM_FONT_SIZE64(16));
    label->setPosition(point);
    label->getFontAtlas()->setAliasTexParameters();
    
    return label;
}
