#include "resources/SoundManager.h"
#include "audio/AudioEngine.h"
#include "platform/FileUtils.h"

#if defined(__EMSCRIPTEN__)
#    include <emscripten/emscripten.h>
#endif

USING_NS_AX;

#if defined(__EMSCRIPTEN__)
// ブラウザ版の BGM は Web Audio で直接鳴らす。
// AudioEngine は長い音声をストリーミング再生するために再生ごとにスレッドを作るが、
// iPhone の Safari では再読み込み後にスレッドを作れず abort することがあるため。
// 効果音・ボイスは短くスレッドを使わないので AudioEngine のまま。
EM_JS(void, mikumo_bgm_play, (const char* pathPtr, float volume), {
    var path = UTF8ToString(pathPtr);
    var bgm = Module.mikumoBgm || (Module.mikumoBgm = { buffers: {}, token: 0 });
    if (!bgm.ctx) {
        var AC = window.AudioContext || window.webkitAudioContext;
        if (!AC) return;
        bgm.ctx = new AC();
        bgm.gain = bgm.ctx.createGain();
        bgm.gain.connect(bgm.ctx.destination);
        document.addEventListener('visibilitychange', function () {
            if (document.hidden) bgm.ctx.suspend(); else bgm.ctx.resume();
        });
    }
    // 再生はタップの処理中に呼ばれるので、ここで再開しておく（iOS の自動再生制限対策）
    if (bgm.ctx.state === 'suspended' && !document.hidden) bgm.ctx.resume();
    bgm.gain.gain.value = volume;
    if (bgm.source) { try { bgm.source.stop(); } catch (e) {} bgm.source = null; }
    var token = ++bgm.token;
    bgm.playing = true;
    if (!bgm.buffers[path]) {
        // デコード済みの曲は 1 曲で数十 MB になるため、直前の 1 曲だけ残す
        bgm.buffers = {};
        var data;
        try { data = FS.readFile(path); } catch (e) { console.error('BGM not found: ' + path); bgm.playing = false; return; }
        var bytes = data.buffer.slice(data.byteOffset, data.byteOffset + data.byteLength);
        bgm.buffers[path] = new Promise(function (resolve, reject) {
            bgm.ctx.decodeAudioData(bytes, resolve, reject);
        });
    }
    bgm.buffers[path].then(function (buffer) {
        if (token !== bgm.token || !bgm.playing) return;
        var src = bgm.ctx.createBufferSource();
        src.buffer = buffer;
        src.loop = true;
        src.connect(bgm.gain);
        src.start();
        bgm.source = src;
    }, function (e) { console.error('BGM decode failed: ' + path, e); });
});

EM_JS(void, mikumo_bgm_stop, (), {
    var bgm = Module.mikumoBgm;
    if (!bgm) return;
    bgm.token++;
    bgm.playing = false;
    if (bgm.source) { try { bgm.source.stop(); } catch (e) {} bgm.source = null; }
});

EM_JS(int, mikumo_bgm_is_playing, (), {
    return Module.mikumoBgm && Module.mikumoBgm.playing ? 1 : 0;
});
#endif

namespace
{
    int bgmAudioId = AudioEngine::INVALID_AUDIO_ID;
    float bgmVolume = 0.3f;
    float effectVolume = 1.0f;

    std::string seFile(const std::string& name) { return "sound/" + name + ".mp3"; }
    std::string voiceFile(const std::string& name) { return "voice/" + name + ".wav"; }

    [[maybe_unused]] bool isBgmPlaying()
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
#if defined(__EMSCRIPTEN__)
    if (!mikumo_bgm_is_playing())
    {
        auto path = FileUtils::getInstance()->fullPathForFilename("sound/" + musicName + ".mp3");
        mikumo_bgm_play(path.c_str(), bgmVolume);
    }
#else
    if (!isBgmPlaying())
    {
        bgmAudioId = AudioEngine::play2d("sound/" + musicName + ".mp3", true, bgmVolume);
    }
#endif
}

void SoundManager::stopBGM()
{
#if defined(__EMSCRIPTEN__)
    mikumo_bgm_stop();
#endif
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
