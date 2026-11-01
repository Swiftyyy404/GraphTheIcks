#include <state/Arrow.h>
#include <State.h>
#include <CONSTANTS.h>

namespace {
bool intersects(float arrowX, float targetX) {
    return arrowX + ARROW_WIDTH >= targetX
        && arrowX <= targetX + CHARACTER_WIDTH;
}
}

Arrow::Arrow(ArrowType _type, ArrowHeight _height, int _lane, float _x)
    : type(_type), height(_height), lane(_lane), x(_x) {}

void Arrow::move(float dt) {
    x += dt * (type == ArrowType::PlayerArrow ? ARROW_SPEED : -ARROW_SPEED);
}

bool Arrow::is_out_of_bounds() const {
    if (type == ArrowType::PlayerArrow) {
        return x > LANES_X + LANE_WIDTH;
    }

    return x + ARROW_WIDTH < LANES_X;
}

Player* Arrow::has_hit_player() {
    if (type != ArrowType::EnemyArrow) return nullptr;

    for (Player& player : players) {
        if (player.isAlive()
            && player.lane == lane
            && intersects(static_cast<float>(x), player.x)) {
            return &player;
        }
    }

    return nullptr;
}

Enemy* Arrow::has_hit_enemy() {
    if (type != ArrowType::PlayerArrow) return nullptr;

    for (Enemy& enemy : enemies) {
        if (enemy.isAlive()
            && enemy.lane == lane
            && intersects(static_cast<float>(x), static_cast<float>(enemy.x))) {
            return &enemy;
        }
    }

    return nullptr;
}
