#ifndef __RESULT_SCENE_H__
#define __RESULT_SCENE_H__

#include "axmol.h"
#include "resources/UserDataStore.h"

USING_NS_AX;

class ResultScene : public Layer
{
public:
    ResultScene();
    virtual ~ResultScene();

    static Scene* createScene();
    CREATE_FUNC(ResultScene);

    virtual bool init() override;

    void tappedSelectButton();
    void tappedSocialButton();

private:
    enum ZOrder
    {
        Bg = 0,
        Menu,
        Font,
    };

    void buildLayout();
    void saveData(StringMapVector charaRankList, int battleRank, int tapCount, int burstCount, int score);
    void displayInfo(StringMapVector charaRankList, int battleRank, int tapCount, int burstCount, int score);

    int battleRank;
    int tapCount;
    int burstCount;
    int score;
};

#endif /* defined(__RESULT_SCENE_H__) */
