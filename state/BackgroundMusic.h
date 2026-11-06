#pragma once

#include <miniaudio.h>

class BackgroundMusic {
    ma_engine engine{};
    ma_sound track{};
    bool sceneFinished = false;
    bool attempted = false;
    bool engineReady = false;
    bool trackReady = false;

public:
    BackgroundMusic() = default;
    ~BackgroundMusic();
    BackgroundMusic(const BackgroundMusic&) = delete;
    BackgroundMusic& operator=(const BackgroundMusic&) = delete;

    void update(bool sceneEnded, bool musicOn, int volume);
};
