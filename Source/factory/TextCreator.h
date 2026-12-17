#ifndef __mikumoburst__TextCreator__
#define __mikumoburst__TextCreator__

#include "axmol.h"

USING_NS_AX;

class TextCreator
{
    
public:
    TextCreator();
    virtual ~TextCreator();
    
    static Label* create(const std::string text, Vec2 point);
    static Label* create(const std::string text, Vec2 point, const std::string fontName);
};

#endif /* defined(__mikumoburst__TextCreator__) */
