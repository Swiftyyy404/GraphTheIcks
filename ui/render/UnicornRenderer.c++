#include <ui/render/UnicornRenderer.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>
#include <cmath>

UnicornRenderer::UnicornRenderer() {
    unicorn.load("sprites/background/UNICORN.png", UNICORN_FRAME_COUNT);
}

void UnicornRenderer::render_unicorn(RectangleRenderer& rectangle_renderer) {
    const float travel_time = (SCREEN_WIDTH + UNICORN_WIDTH) / UNICORN_SPEED;
    const float cycle_time = std::fmod(current_time, UNICORN_INTERVAL + travel_time);
    if (cycle_time < UNICORN_INTERVAL) return;

    const float time = cycle_time - UNICORN_INTERVAL;
    const float height = UNICORN_WIDTH / unicorn.frameAspect();
    const float x = SCREEN_WIDTH - time * UNICORN_SPEED;
    const float y = SCREEN_HEIGHT - UNICORN_TOP_OFFSET - height;
    const int frame = looping_frame(time, UNICORN_ANIMATION_FPS, unicorn.frameCount);

    // Leave out the white separators between the sprite's frames.
    glm::vec4 uv = unicorn.frameUV(frame);
    const float padding = 2.0f / unicorn.width;
    uv.x += padding;
    uv.z -= padding * 2.0f;

    rectangle_renderer.draw(x, y, UNICORN_WIDTH, height, unicorn.texture, glm::vec4(1.0f), uv);
}

void UnicornRenderer::exterminate() {
    unicorn.exterminate();
}
