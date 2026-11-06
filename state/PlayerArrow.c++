#include <state/PlayerArrow.h>
#include <State.h>
#include <CONSTANTS.h>

namespace {
bool intersects(float arrowX, float targetX) {
    return arrowX + ARROW_WIDTH >= targetX
        && arrowX <= targetX + CHARACTER_WIDTH;
}
}

PlayerArrow::PlayerArrow(int _lane, float _x)
    : lane(_lane), x(_x) {}

void PlayerArrow::move(float dt) {
    if (exploding) {
        explosion_time += dt;
        return;
    }

    x += dt * ARROW_SPEED;
}

bool PlayerArrow::is_out_of_bounds() const {
    if (exploding) return false;

    return x + ARROW_WIDTH > LANES_X + LANE_WIDTH;
}

Enemy* PlayerArrow::has_hit_enemy() {
    if (exploding) return nullptr;

    for (Enemy& enemy : enemies) {
        if (enemy.isAlive()
            && enemy.lane == lane
            && intersects(static_cast<float>(x), static_cast<float>(enemy.x))) {
            return &enemy;
        }
    }

    return nullptr;
}

void PlayerArrow::hit_enemy() {
    if (exploding) return;

    if (Enemy* enemy = has_hit_enemy()) {
        if (audio_manager.soundOn) {
            audio_manager.play_sound("sounds/Fireball Explosion.wav");
        }

        enemy->takeDamage(ARROW_DAMAGE);
        exploding = true;
        explosion_time = 0.0f;
    }
}

int PlayerArrow::get_lane() const {
    return lane;
}

float PlayerArrow::get_x() const {
    return x;
}

bool PlayerArrow::is_exploding() const {
    return exploding;
}

bool PlayerArrow::is_done_exploding() const {
    return exploding && explosion_time >= ARROW_EXPLOSION_DURATION;
}

float PlayerArrow::get_explosion_time() const {
    return explosion_time;
}
