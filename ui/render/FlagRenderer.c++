#include <ui/render/FlagRenderer.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>

FlagRenderer::FlagRenderer() {
    flag.load("sprites/background/FLAG_WAVING.png", FLAG_FRAME_COUNT);
}

void FlagRenderer::render_flag(RectangleRenderer& rectangle_renderer) {
    const float height = FLAG_WIDTH / flag.frameAspect();
    const int frame = looping_frame(current_time, FLAG_ANIMATION_FPS, flag.frameCount);

    rectangle_renderer.draw(FLAG_X, FLAG_Y, FLAG_WIDTH, height,
        flag.texture, glm::vec4(1.0f), flag.frameUV(frame));
}

void FlagRenderer::exterminate() {
    flag.exterminate();
}
