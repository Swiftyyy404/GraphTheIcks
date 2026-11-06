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
        upperRanged[idx(EnemyStatus::WALKING)].load("sprites/ice-king/ICE_KING_WALKING.png", 6);
        upperRanged[idx(EnemyStatus::ATTACKING)].load("sprites/ice-king/ICE_KING_ATTACK.png", ICE_KING_ATTACK_FRAMES);
        upperRanged[idx(EnemyStatus::DYING)].load("sprites/ice-king/ICE_KING_DYING.png", 6);

        // dah lower ranged enemy
        lowerRanged[idx(EnemyStatus::WALKING)].load("sprites/gunter/GUNTER_WALKING.png", 8);
        lowerRanged[idx(EnemyStatus::ATTACKING)].load("sprites/gunter/GUNTER_ATTACKING.png", PENGUIN_ATTACK_FRAMES);
        lowerRanged[idx(EnemyStatus::DYING)].load("sprites/gunter/GUNTER_DYING.png", 6);

        // melee enemy!
        meleeEnemy[idx(EnemyStatus::WALKING)].load("sprites/marceline/MARCELINE_WALKING.png", 6);
        meleeEnemy[idx(EnemyStatus::ATTACKING)].load("sprites/marceline/MARCELINE_ATTACKING.png", 6);
        meleeEnemy[idx(EnemyStatus::DYING)].load("sprites/marceline/MARCELINE_DYING.png", 6);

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

        const bool melee = e.getEnemyType() == EnemyType::MeleeEnemy;
        const bool king_attack = e.getEnemyType() == EnemyType::UpperRangedEnemy
            && real == EnemyStatus::ATTACKING;
        const float base_height = melee ? MELEE_ENEMY_HEIGHT
            : e.getEnemyType() == EnemyType::LowerRangedEnemy ? LOWER_RANGED_ENEMY_HEIGHT : ENEMY_HEIGHT;
        const float height = base_height * (king_attack ? ICE_KING_ATTACK_HEIGHT_SCALE : 1.0f);
        const float width = height * sheet.frameAspect();

        float x_offset;
        if (e.getEnemyType() == EnemyType::UpperRangedEnemy)
            x_offset = ICE_KING_X_OFFSET;
        else if (e.getEnemyType() == EnemyType::LowerRangedEnemy)
            x_offset = GUNTER_X_OFFSET;
        else
            x_offset = ENEMY_X_OFFSET;

        const float x = e.x + x_offset + (king_attack ? ICE_KING_ATTACK_X_OFFSET : 0.0f);
        const float y = LANE_Y(e.lane) + (melee ? MELEE_ENEMY_FOOT_OFFSET : ENEMY_FOOT_OFFSET) + (king_attack ? ICE_KING_ATTACK_Y_OFFSET : 0.0f);

        const float h = e.getHealthRatio();
        const glm::vec4 tint = glm::vec4(1.0f, h, h, 1.0f); // Reddish tint as health drops

        rectangle_renderer.draw(x, y, width, height, sheet.texture, tint, sheet.frameUV(frame));
        drawHealthBar(rectangle_renderer, x, y + height * HEAD_TOP, width, h);
    }
}

void EnemyRenderer::exterminate() {
    for (int i = 0; i < NUM_STATUSES; i++) {
        upperRanged[i].exterminate();
        lowerRanged[i].exterminate();
        meleeEnemy[i].exterminate();
    }
}
