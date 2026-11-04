#include <glad/gl.h>

#include <ui/render/ArrowRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>

namespace {
const float PLAYER_ARROW_Y_OFFSET = 35.0f;
const float UPPER_ARROW_Y_OFFSET = 55.0f;
const float LOWER_ARROW_Y_OFFSET = 10.0f;
}

ArrowRenderer::ArrowRenderer() {
    try {
        player_arrow_texture = load_texture("sprites/projectile/FIREBALL.png");
        upper_enemy_arrow_texture = load_texture("sprites/projectile/SNOW.png");
        lower_enemy_arrow_texture = load_texture("sprites/projectile/BOTTLE.png");
    } catch (...) {
        exterminate();
        throw;
    }
}

void ArrowRenderer::render_arrows(RectangleRenderer& rectangle_renderer) {
    for (const PlayerArrow& arrow : player_arrows) {
        rectangle_renderer.draw(
            arrow.get_x(),
            LANE_Y(arrow.get_lane()) + PLAYER_ARROW_Y_OFFSET,
            ARROW_WIDTH,
            ARROW_WIDTH,
            player_arrow_texture
        );
    }

    for (const EnemyArrow& arrow : enemy_arrows) {
        const bool upper_arrow = arrow.get_arrow_type() == ArrowType::UpperArrow;
        const float y_offset = upper_arrow
            ? UPPER_ARROW_Y_OFFSET
            : LOWER_ARROW_Y_OFFSET;
        const unsigned int texture = upper_arrow
            ? upper_enemy_arrow_texture
            : lower_enemy_arrow_texture;

        rectangle_renderer.draw(
            arrow.get_x(),
            LANE_Y(arrow.get_lane()) + y_offset,
            ARROW_WIDTH,
            ARROW_WIDTH,
            texture
        );
    }
}

void ArrowRenderer::exterminate() {
    if (player_arrow_texture != 0) {
        glDeleteTextures(1, &player_arrow_texture);
        player_arrow_texture = 0;
    }
    if (upper_enemy_arrow_texture != 0) {
        glDeleteTextures(1, &upper_enemy_arrow_texture);
        upper_enemy_arrow_texture = 0;
    }
    if (lower_enemy_arrow_texture != 0) {
        glDeleteTextures(1, &lower_enemy_arrow_texture);
        lower_enemy_arrow_texture = 0;
    }
}