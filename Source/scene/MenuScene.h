#ifndef __MENU_SCENE_H__
#define __MENU_SCENE_H__

#include "axmol.h"

USING_NS_AX;

class MenuScene : public Layer
{
public:
    static Scene* createScene();
    CREATE_FUNC(MenuScene);

    virtual bool init() override;

    void tappedInformationButton();
    void tappedBackButton();

private:
    void buildLayout();
};

#endif /* defined(__MENU_SCENE_H__) */
