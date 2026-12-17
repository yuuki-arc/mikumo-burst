#ifndef __mikumoburst__UserDataStore__
#define __mikumoburst__UserDataStore__

#include "axmol.h"
#include "JSONDefault/JSONDefault.h"

USING_NS_AX;

typedef std::map<std::string, std::string> RankMap;
typedef std::vector<RankMap> StringMapVector;

class UserDataStore
{
private:
    UserDataStore();
    static UserDataStore* instance;
    // 保存先（UserDefault はブラウザで mmap が永続化されないため、JSON ファイルで保存する）
    ax::extension::JSONDefault* userDefault;
    std::string rankListJson;
    void initialize();
    void flush();
    
public:
    static UserDataStore* getInstance();

    void setupData();
    StringMapVector getDefaultRankList();
    
    void setDataStoredOn();
    bool isDataStored();

    void setBattleCount(int value);
    int getBattleCount();
    
    void setRankList(StringMapVector rankList);
    StringMapVector getRankList();

    void setTotalRank(int value);
    int getTotalRank();
    
    void setTotalScore(int value);
    int getTotalScore();

    void setTotalTap(int value);
    int getTotalTap();
    
    void setTotalBurst(int value);
    int getTotalBurst();
    
//    void setScoreTable(StringMapVector scoreList);
//    StringMapVector getScoreTable();
    
};

#endif /* defined(__mikumoburst__UserDataStore__) */
