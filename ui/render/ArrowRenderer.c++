#include <ui/render/ArrowRenderer.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>

ArrowRenderer::ArrowRenderer() {
    try {
        player_arrow.load("sprites/projectile/FIREBALL.png", 3);
        player_arrow_explosion.load("sprites/projectile/FIREBALL_EXPLOSION.png", 2);
        upper_enemy_arrow.load("sprites/projectile/SNOW.png", 2);
        upper_enemy_arrow_explosion.load("sprites/projectile/SNOW_EXPLOSION.png", 2);
        lower_enemy_arrow.load("sprites/projectile/BOTTLE.png", 2);
        lower_enemy_arrow_smash.load("sprites/projectile/BOTTLE_SMASH.png", 2);
    } catch (...) {
        exterminate();
        throw;
    }
}

void ArrowRenderer::render_arrows(RectangleRenderer& rectangle_renderer) {
    const int player_frame = looping_frame(current_time, PROJECTILE_ANIMATION_FPS, player_arrow.frameCount);
    for (const PlayerArrow& arrow : player_arrows) {
        const SpriteSheet& sheet = arrow.is_exploding()
            ? player_arrow_explosion
            : player_arrow;
        const int frame = arrow.is_exploding()
            ? oneshot_frame(arrow.get_explosion_time(), ARROW_EXPLOSION_DURATION, sheet.frameCount)
            : player_frame;

        rectangle_renderer.draw(
            arrow.get_x() + PLAYER_ARROW_X_OFFSET,
            LANE_Y(arrow.get_lane()) + PLAYER_ARROW_Y_OFFSET,
            ARROW_WIDTH,
            ARROW_WIDTH,
            sheet.texture,
            glm::vec4(1.0f),
            sheet.frameUV(frame)
        );
    }

    for (const EnemyArrow& arrow : enemy_arrows) {
        const bool upper_arrow = arrow.get_arrow_type() == ArrowType::UpperArrow;
        const float y_offset = upper_arrow
            ? UPPER_ARROW_Y_OFFSET
            : LOWER_ARROW_Y_OFFSET;
        const SpriteSheet& sheet = upper_arrow
            ? (arrow.is_exploding() ? upper_enemy_arrow_explosion : upper_enemy_arrow)
            : (arrow.is_exploding() ? lower_enemy_arrow_smash : lower_enemy_arrow);
        const int frame = arrow.is_exploding()
            ? oneshot_frame(arrow.get_explosion_time(), ARROW_EXPLOSION_DURATION, sheet.frameCount)
            : looping_frame(current_time, PROJECTILE_ANIMATION_FPS, sheet.frameCount);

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
    player_arrow_explosion.exterminate();
    upper_enemy_arrow.exterminate();
    upper_enemy_arrow_explosion.exterminate();
    lower_enemy_arrow.exterminate();
    lower_enemy_arrow_smash.exterminate();
}
