#ifndef __mikumoburst__SoundManager__
#define __mikumoburst__SoundManager__

#include <string>

/**
 *  BGM・効果音・ボイスの再生（ax::AudioEngine を利用）
 */
class SoundManager
{
public:
    static void setVolume(float bgmVolume, float effectVolume);
    static void playBGM(const std::string& musicName, bool forceStart = false);
    static void stopBGM();
    static void preloadSE(const std::string& seName);
    static void playSE(const std::string& seName);
    static void preloadVoice(const std::string& voiceName);
    static void playVoice(const std::string& voiceName);
};

#endif /* defined(__mikumoburst__SoundManager__) */
