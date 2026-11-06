#include "BackgroundMusic.h"

#include <algorithm>
#include <iostream>

BackgroundMusic::~BackgroundMusic() {
    if (trackReady) ma_sound_uninit(&track);
    if (engineReady) ma_engine_uninit(&engine);
}

void BackgroundMusic::update(bool sceneEnded, bool musicOn, int volume) {
    // Once unlocked, menus, pauses, wins, losses, and restarts do not reset the music.
    sceneFinished = sceneFinished || sceneEnded;
    if (!sceneFinished) return;

    if (musicOn && !attempted) {
        attempted = true;
        ma_result result = ma_engine_init(nullptr, &engine);
        engineReady = result == MA_SUCCESS;
        if (engineReady) {
            result = ma_sound_init_from_file(&engine, "sounds/Background Sound.wav",
                MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION,
                nullptr, nullptr, &track);
            trackReady = result == MA_SUCCESS;
        }
        if (!trackReady) {
            std::cerr << "Could not initialize background music (" << result << ").\n";
            return;
        }
        ma_sound_set_looping(&track, MA_TRUE);
    }

    if (!trackReady) return;
    ma_sound_set_volume(&track, std::clamp(volume, 0, 100) / 100.0f);
    if (musicOn && !ma_sound_is_playing(&track)) {
        ma_sound_start(&track);
    } else if (!musicOn && ma_sound_is_playing(&track)) {
        ma_sound_stop(&track);
    }
}
