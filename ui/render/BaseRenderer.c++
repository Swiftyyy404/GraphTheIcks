#include <glad/gl.h>

#include <ui/render/BaseRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>

BaseRenderer::BaseRenderer() {
    try {
        home_base_texture = load_texture("sprites/background/HOME_BASE.png");
        enemy_base_texture = load_texture("sprites/background/ENEMY_BASE.png");
        fence_texture = load_texture("sprites/background/FENCE.png");
    } catch (...) {
        exterminate();
        throw;
    }
}

void BaseRenderer::render_bases(RectangleRenderer& rectangle_renderer) {
    rectangle_renderer.draw(HOME_BASE_X, HOME_BASE_Y, HOME_BASE_WIDTH, HOME_BASE_HEIGHT, home_base_texture);
    rectangle_renderer.draw(ENEMY_BASE_X, ENEMY_BASE_Y, ENEMY_BASE_WIDTH, ENEMY_BASE_HEIGHT, enemy_base_texture);
}

void BaseRenderer::render_fence(RectangleRenderer& rectangle_renderer) {
    rectangle_renderer.draw(FENCE_X, FENCE_Y, FENCE_WIDTH, FENCE_HEIGHT, fence_texture);
}

void BaseRenderer::exterminate() {
    glDeleteTextures(1, &home_base_texture);
    glDeleteTextures(1, &enemy_base_texture);
    glDeleteTextures(1, &fence_texture);
}
