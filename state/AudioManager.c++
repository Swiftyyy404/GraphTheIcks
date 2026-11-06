#define MINIAUDIO_IMPLEMENTATION
#include "AudioManager.h"
#include <iostream>

AudioManager::AudioManager() {
    const ma_result result = ma_engine_init(nullptr, &engine);
    setVolume(volume);
}

void AudioManager::play_sound(const char* path) {
    const ma_result result = ma_engine_play_sound(&engine, path, nullptr);
    if (result != MA_SUCCESS) {
        std::cerr << "Could not play sound: " << path << " (" << result << ")\n";
    }
}

void AudioManager::setSoundOn() {
    soundOn = true;
}

void AudioManager::setSoundOff() {
    soundOn = false;
}

void AudioManager::setMusicOn() {
    musicOn = true;
}

void AudioManager::setMusicOff() {
    musicOn = false;
}

void AudioManager::setVolume(int volume) {
    ma_engine_set_volume(&engine, volume / 100.0f);
}

void AudioManager::shutdown() {
    ma_engine_uninit(&engine);
}
