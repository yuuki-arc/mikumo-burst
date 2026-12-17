#ifndef __mikumoburst__EffectManager__
#define __mikumoburst__EffectManager__

#include "axmol.h"

USING_NS_AX;

class EffectManager
{
public:
    Sprite* effectPurified(std::string effectName, Vec2 location, float scale, float delay = 0.1f);
    Sprite* effectPurifiedTwice(std::string effectName, Vec2 location, float scale, float delay = 0.1f);
private:
    Animate* createFrameAnimation(std::string effectName, Vec2 location, float scale, float delay = 0.1f);
};

#endif /* defined(__mikumoburst__EffectManager__) */
