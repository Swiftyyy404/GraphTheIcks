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
    x += dt * ARROW_SPEED;
}

bool PlayerArrow::is_out_of_bounds() const {
    return x + ARROW_WIDTH > LANES_X + LANE_WIDTH;
}

Enemy* PlayerArrow::has_hit_enemy() {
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
    if (Enemy* enemy = has_hit_enemy()) {
        enemy->takeDamage(ARROW_DAMAGE);
    }
}

int PlayerArrow::get_lane() const {
    return lane;
}

float PlayerArrow::get_x() const {
    return x;
}
