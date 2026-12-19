#ifndef __TITLE_SCENE_H__
#define __TITLE_SCENE_H__

#include "axmol.h"

USING_NS_AX;

class TitleScene : public Layer
{
public:
    static Scene* createScene();
    CREATE_FUNC(TitleScene);

    virtual bool init() override;

    void tappedStartButton();

private:
    void buildLayout();
};

#endif /* defined(__TITLE_SCENE_H__) */
