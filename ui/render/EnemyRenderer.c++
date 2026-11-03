#include <ui/render/EnemyRenderer.h>
#include <ui/render/HealthBar.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>

static int idx(EnemyStatus status) {
    return static_cast<int>(status);             }

static int frame_for(EnemyStatus status, float time, int frameCount){
    switch (status) {
    case EnemyStatus::ATTACKING:
        return oneshot_frame(time, ATTACK_ANIM_DURATION, frameCount);
    case EnemyStatus::DYING:
         return oneshot_frame(time, DEATH_DURATION, frameCount);
    default:
        return looping_frame(time, ANIMATION_FPS, frameCount);
    }
}

EnemyRenderer::EnemyRenderer() {
    try {
        // el upper ranged enemy
        upperRanged[idx(EnemyStatus::WALKING)].load("sprites/upper_ranged/UPPER_WALKING.png", 8);
        upperRanged[idx(EnemyStatus::ATTACKING)].load("sprites/upper_ranged/UPPER_ATTACKING.png", 6);
        upperRanged[idx(EnemyStatus::STANDING)].load("sprites/upper_ranged/UPPER_STANDING.png", 4);
        upperRanged[idx(EnemyStatus::DYING)].load("sprites/upper_ranged/UPPER_DYING.png", 8);

        // dah lower ranged enemy
        lowerRanged[idx(EnemyStatus::WALKING)].load("sprites/lower_ranged/LOWER_WALKING.png", 8);
        lowerRanged[idx(EnemyStatus::ATTACKING)].load("sprites/lower_ranged/LOWER_ATTACKING.png", 6);
        lowerRanged[idx(EnemyStatus::STANDING)].load("sprites/lower_ranged/LOWER_STANDING.png", 4);
        lowerRanged[idx(EnemyStatus::DYING)].load("sprites/lower_ranged/LOWER_DYING.png", 8);

        // melee enemy!
        meleeEnemy[idx(EnemyStatus::WALKING)].load("sprites/melee_enemy/MELEE_WALKING.png", 8);
        meleeEnemy[idx(EnemyStatus::ATTACKING)].load("sprites/melee_enemy/MELEE_ATTACKING.png", 6);
        meleeEnemy[idx(EnemyStatus::STANDING)].load("sprites/melee_enemy/MELEE_STANDING.png", 4);
        meleeEnemy[idx(EnemyStatus::DYING)].load("sprites/melee_enemy/MELEE_DYING.png", 8);

    } catch (...) {
        exterminate(); throw;
    }
}

SpriteSheet *EnemyRenderer::sheets_for(EnemyType type) {
    switch (type) {
    case EnemyType::UpperRangedEnemy:
        return upperRanged;
    case EnemyType::LowerRangedEnemy:
        return lowerRanged;
    default:
        return meleeEnemy;
    }
}

void EnemyRenderer::render_enemies(RectangleRenderer &rectangle_renderer) {
    for (const Enemy &e : enemies) {
        SpriteSheet *sheets = sheets_for(e.getEnemyType());

        EnemyStatus real = e.status;
        bool frozen = false;
        if (!sheets[idx(real)].isLoaded()) {
            real = EnemyStatus::WALKING;
            frozen = true;
        }

        const SpriteSheet& sheet = sheets[idx(real)];
        const int frame = frozen ? 0 : frame_for(real, e.statusTime, sheet.frameCount);

        // Enemy sizing (adjusting to a standard ENEMY_HEIGHT constant if it exists, or a fallback)
        const float height = 64.0f; // Fallback height if ENEMY_HEIGHT is not in CONSTANTS.h
        const float width = height * sheet.frameAspect();
        const float x = e.x;
        const float y = LANE_Y(e.lane) + 0.0f; // Assuming enemies sit on the lane base

        const float h = e.getHealthRatio();
        const glm::vec4 tint = glm::vec4(1.0f, h, h, 1.0f); // Reddish tint as health drops

        rectangle_renderer.draw(x, y, width, height, sheet.texture, tint, sheet.frameUV(frame));
        drawHealthBar(rectangle_renderer, x, y + height, width, h);
    }
}

void EnemyRenderer::exterminate() {
    for (int i = 0; i < NUM_STATUSES; i++) {
        upperRanged[i].exterminate();
        lowerRanged[i].exterminate();
        meleeEnemy[i].exterminate();
    }
}
