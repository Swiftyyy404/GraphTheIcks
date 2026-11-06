#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

#include "audio.h"
#include <iostream>

namespace {
    ma_engine engine;
    bool initialized = false;
}

bool audio::init() {
    if (initialized) return true;

    const ma_result result = ma_engine_init(nullptr, &engine);
    initialized = result == MA_SUCCESS;
    if (!initialized) {
        std::cerr << "Audio initialization failed (" << result
                  << "); continuing without sound.\n";
    }
    return initialized;
}

bool audio::play_sound(const char* path) {
    if (!initialized || path == nullptr) return false;

    const ma_result result = ma_engine_play_sound(&engine, path, nullptr);
    if (result != MA_SUCCESS) {
        std::cerr << "Could not play sound: " << path << " (" << result << ")\n";
    }
    return result == MA_SUCCESS;
}

void audio::shutdown() {
    if (initialized) {
        ma_engine_uninit(&engine);
        initialized = false;
    }
}
