#ifndef __SELECT_SCENE_H__
#define __SELECT_SCENE_H__

#include "axmol.h"

USING_NS_AX;

class SelectScene : public Layer
{
public:
    static Scene* createScene();
    CREATE_FUNC(SelectScene);

    virtual bool init() override;

    void tappedChangeButton();
    void tappedBattleButton();
    void tappedBossButton();
    void tappedMenuButton();

private:
    enum ZOrder
    {
        Bg = 0,
        Persona,
        PersonaHp,
        Menu,
        Font,
    };

    enum Tag
    {
        Character = 0,
        RankStr,
        Rank,
    };

    void buildLayout();
    void displayInfo();
    void changeCharacter();

    Vec2 charaPos;
};

#endif /* defined(__SELECT_SCENE_H__) */
