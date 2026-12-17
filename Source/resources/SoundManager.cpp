#include "resources/SoundManager.h"
#include "audio/AudioEngine.h"

USING_NS_AX;

namespace
{
    int bgmAudioId = AudioEngine::INVALID_AUDIO_ID;
    float bgmVolume = 0.3f;
    float effectVolume = 1.0f;

    std::string seFile(const std::string& name) { return "sound/" + name + ".mp3"; }
    std::string voiceFile(const std::string& name) { return "voice/" + name + ".wav"; }

    bool isBgmPlaying()
    {
        return bgmAudioId != AudioEngine::INVALID_AUDIO_ID &&
               AudioEngine::getState(bgmAudioId) == AudioEngine::AudioState::PLAYING;
    }
}

void SoundManager::setVolume(float bgm, float effect)
{
    bgmVolume = bgm;
    effectVolume = effect;
}

void SoundManager::playBGM(const std::string& musicName, bool forceStart)
{
    if (forceStart)
    {
        stopBGM();
    }
    if (!isBgmPlaying())
    {
        bgmAudioId = AudioEngine::play2d("sound/" + musicName + ".mp3", true, bgmVolume);
    }
}

void SoundManager::stopBGM()
{
    if (bgmAudioId != AudioEngine::INVALID_AUDIO_ID)
    {
        AudioEngine::stop(bgmAudioId);
        bgmAudioId = AudioEngine::INVALID_AUDIO_ID;
    }
}

void SoundManager::preloadSE(const std::string& seName)
{
    AudioEngine::preload(seFile(seName));
}

void SoundManager::playSE(const std::string& seName)
{
    AudioEngine::play2d(seFile(seName), false, effectVolume);
}

void SoundManager::preloadVoice(const std::string& voiceName)
{
    AudioEngine::preload(voiceFile(voiceName));
}

void SoundManager::playVoice(const std::string& voiceName)
{
    AudioEngine::play2d(voiceFile(voiceName), false, effectVolume);
}
