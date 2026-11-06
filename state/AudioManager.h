#pragma once

#include <miniaudio.h>

class AudioManager {
  private:
    ma_engine engine{};
    bool initialized = false;


  public:
    bool soundOn = true, musicOn = true;
    int volume = 100;

    AudioManager();

    AudioManager(const AudioManager&) = delete;
    AudioManager& operator=(const AudioManager&) = delete;

    void play_sound(const char* path);

    void setVolume(int x);  // x goes from 0 to 100
    
    void setSoundOn();
    void setMusicOn();

    void setSoundOff();
    void setMusicOff();

    void shutdown();
};
