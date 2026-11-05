#include <ui/render/ArrowRenderer.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>

ArrowRenderer::ArrowRenderer() {
    try {
        player_arrow.load("sprites/projectile/FIREBALL.png", 3);
        upper_enemy_arrow.load("sprites/projectile/SNOW.png", 2);
        lower_enemy_arrow.load("sprites/projectile/BOTTLE.png", 2);
    } catch (...) {
        exterminate();
        throw;
    }
}

void ArrowRenderer::render_arrows(RectangleRenderer& rectangle_renderer) {
    const int player_frame = looping_frame(current_time, PROJECTILE_ANIMATION_FPS, player_arrow.frameCount);
    for (const PlayerArrow& arrow : player_arrows) {
        rectangle_renderer.draw(
            arrow.get_x() + PLAYER_ARROW_X_OFFSET,
            LANE_Y(arrow.get_lane()) + PLAYER_ARROW_Y_OFFSET,
            ARROW_WIDTH,
            ARROW_WIDTH,
            player_arrow.texture,
            glm::vec4(1.0f),
            player_arrow.frameUV(player_frame)
        );
    }

    for (const EnemyArrow& arrow : enemy_arrows) {
        const bool upper_arrow = arrow.get_arrow_type() == ArrowType::UpperArrow;
        const float y_offset = upper_arrow
            ? UPPER_ARROW_Y_OFFSET
            : LOWER_ARROW_Y_OFFSET;
        const SpriteSheet& sheet = upper_arrow
            ? upper_enemy_arrow
            : lower_enemy_arrow;
        const int frame = looping_frame(current_time, PROJECTILE_ANIMATION_FPS, sheet.frameCount);

        rectangle_renderer.draw(
            arrow.get_x() + ENEMY_ARROW_X_OFFSET,
            LANE_Y(arrow.get_lane()) + y_offset,
            ARROW_WIDTH,
            ARROW_WIDTH,
            sheet.texture,
            glm::vec4(1.0f),
            sheet.frameUV(frame)
        );
    }
}

void ArrowRenderer::exterminate() {
    player_arrow.exterminate();
    upper_enemy_arrow.exterminate();
    lower_enemy_arrow.exterminate();
}
