#include <ui/render/PlayerRenderer.h>
#include <ui/render/HealthBar.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>


static int idx(PlayerStatus status) {
    return static_cast<int>(status);
}

static int frame_for(PlayerStatus status, float time, int frameCount){
    switch (status) {
    case PlayerStatus::JUMPING:
        return oneshot_frame(time, JUMP_DURATION, frameCount);
    case PlayerStatus::DUCKING:
        return oneshot_frame(time, DUCK_DURATION, frameCount);
    case PlayerStatus::ATTACKING:
        return oneshot_frame(time, ATTACK_ANIM_DURATION, frameCount);
    case PlayerStatus::DYING:
         return oneshot_frame(time, DEATH_DURATION, frameCount);
    default:
        return looping_frame(time, ANIMATION_FPS, frameCount);
    }
}

PlayerRenderer::PlayerRenderer() {
    try{
        fin[idx(PlayerStatus::WALKING)].load("sprites/fin/FIN_WALKING.png", 8);
        fin[idx(PlayerStatus::STANDING)].load("sprites/fin/FIN_STANDING.png", 7);
        fin[idx(PlayerStatus::ATTACKING)].load("sprites/fin/FIN_ATTACKING.png", 7);
        fin[idx(PlayerStatus::JUMPING)].load("sprites/fin/FIN_JUMPING.png", 8);
        fin[idx(PlayerStatus::DUCKING)].load("sprites/fin/FIN_DUCKING.png", 3);
        fin[idx(PlayerStatus::DYING)].load("sprites/fin/FIN_DYING.png", 11);

        flame_princess[idx(PlayerStatus::WALKING)].load("sprites/flame_princess/FLAME_PRINCESS_WALKING.png", 8);
        flame_princess[idx(PlayerStatus::ATTACKING)].load("sprites/flame_princess/FLAME_PRINCESS_ATTACKING.png", 4);
        flame_princess[idx(PlayerStatus::JUMPING)].load("sprites/flame_princess/FLAME_PRINCESS_JUMPING.png", 8);
        flame_princess[idx(PlayerStatus::DUCKING)].load("sprites/flame_princess/FLAME_PRINCESS_DUCKING.png", 6);
        flame_princess[idx(PlayerStatus::DYING)].load("sprites/flame_princess/FLAME_PRINCESS_DYING.png", 6);

        jake[idx(PlayerStatus::STANDING)].load("sprites/jake/JAKE_STANDING.png", 7);
        jake[idx(PlayerStatus::DYING)].load("sprites/jake/JAKE_DYING.png", 8);
    }catch(...){
        exterminate();
        throw;
    }
}

SpriteSheet *PlayerRenderer::sheets_for(PlayerType type) {
    switch (type) {
    case PlayerType::MeleePlayer:
        return fin;
    case PlayerType::RangedPlayer:
        return flame_princess;
    default:
        return jake;
    }
}

void PlayerRenderer::render_players(RectangleRenderer &rectangle_renderer) {
    for (const Player &p : players){
        SpriteSheet *sheets = sheets_for(p.getPlayerType());

        PlayerStatus real = p.status;
        bool frozen = false;
        if (!sheets[idx(real)].isLoaded()) {
            if (sheets[idx(PlayerStatus::STANDING)].isLoaded())
                real = PlayerStatus::STANDING;
            else {
                real = PlayerStatus::WALKING;
                frozen = true;
            }
        }

        const SpriteSheet& sheet = sheets[idx(real)];

        const int frame = frozen ? 0 : frame_for(real, p.statusTime, sheet.frameCount);

        const float height = PLAYER_HEIGHT;
        const float width = height * sheet.frameAspect();
        const float x = p.x;
        const float y = LANE_Y(p.lane) + PLAYER_FOOT_OFFSET;

        const float h = p.getHealthRatio();
        const glm::vec4 tint = glm::vec4(1.0f, h, h, 1.0f);

        rectangle_renderer.draw(x, y, width, height, sheet.texture, tint, sheet.frameUV(frame));
        drawHealthBar(rectangle_renderer, x, y + height, width, p.getHealthRatio());
    }
}

void PlayerRenderer::exterminate() {
    for (int i = 0; i < NUM_STATUSES; i++) {
        fin[i].exterminate();
        flame_princess[i].exterminate();
        jake[i].exterminate();
    }
}
