#pragma once

namespace audio {
    // A failed initialization leaves the game playable without sound.
    bool init();
    bool play_sound(const char* path);
    void shutdown();
}
