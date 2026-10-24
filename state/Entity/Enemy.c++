#include "Enemy.h"
#include "State.h"

#include <algorithm>

Enemy::Enemy(EnemyType _type, int _lane) {
    type = _type;
    lane  = _lane;
}

void Enemy::move(float dt) {
    if (!canMove()) return;

    if (type == EnemyType::MeleeEnemy) {
        x += dt * MELEE_ENELY_SPEED;
    } else {
        x += dt * ENEMY_SPEED;
    }
}

void Enemy::takeDamage(int dmg) {
    health = std::max(health - dmg, 0);
}

bool Enemy::isAlive() const {
    return health > 0;
}

bool Enemy::canMove() const {
    for (const auto& p : players) {
        if (p.lane == lane && p.x + PLAYER_WIDTH >= x) {
            return false;
        }
    }

    return true;
}