#include <glad/gl.h>

#include <ui/render/BaseRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>

BaseRenderer::BaseRenderer() {
    try {
        int width, height;
        home_base_texture = load_texture("sprites/background/HOME_BASE.png", &width, &height);
        home_base_aspect = static_cast<float>(width) / height;

        enemy_base_texture = load_texture("sprites/background/ENEMY_BASE.png", &width, &height);
        enemy_base_aspect = static_cast<float>(width) / height;

        fence_texture = load_texture("sprites/background/FENCE.png", &width, &height);
        fence_aspect = static_cast<float>(width) / height;
    } catch (...) {
        exterminate();
        throw;
    }
}

void BaseRenderer::render_bases(RectangleRenderer& rectangle_renderer) {
    const float home_height = HOME_BASE_WIDTH / home_base_aspect;
    const float enemy_height = ENEMY_BASE_WIDTH / enemy_base_aspect;
    const float home_y = BASE_CENTER_Y - home_height / 2.0f;
    const float enemy_y = BASE_CENTER_Y - enemy_height / 2.0f;

    rectangle_renderer.draw(HOME_BASE_X, home_y, HOME_BASE_WIDTH, home_height, home_base_texture);
    rectangle_renderer.draw(ENEMY_BASE_X, enemy_y, ENEMY_BASE_WIDTH, enemy_height, enemy_base_texture);
}

void BaseRenderer::render_fence(RectangleRenderer& rectangle_renderer) {
    rectangle_renderer.draw(FENCE_X, FENCE_Y, FENCE_HEIGHT * fence_aspect,
        FENCE_HEIGHT, fence_texture);
}

void BaseRenderer::exterminate() {
    glDeleteTextures(1, &home_base_texture);
    glDeleteTextures(1, &enemy_base_texture);
    glDeleteTextures(1, &fence_texture);
}
