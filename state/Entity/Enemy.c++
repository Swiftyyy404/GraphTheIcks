#include "Enemy.h"
#include "State.h"
#include "state/EnemyArrow.h"

#include <algorithm>
#include <cassert>

Enemy::Enemy(EnemyType _type, int _lane) {
    type = _type;
    lane  = _lane;
    x = ENEMY_BASE_X;
    health = maxHealth = (type == EnemyType::MeleeEnemy ? 7 : 5);
    damage = (type == EnemyType::MeleeEnemy ? 2 : 1);
}

void Enemy::move(float dt) {
    if (!canMove()) return;

    if (type == EnemyType::MeleeEnemy) {
        x += dt * MELEE_ENEMY_SPEED;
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
        if (p.isAlive() && p.lane == lane && p.x + PLAYER_WIDTH >= x)
        {
            return false;
        }
    }

    return true;
}



void Enemy::updateAttackCooldown(float dt) {
    attackCooldown = std::max(attackCooldown - dt, 0.0f);
}



void Enemy::resetAttackCooldown() {
        attackCooldown = ATTACK_INTERVAL;

}    
bool Enemy::canAttack() {
    if (attackCooldown > 0.0f) {
        return false;
    }
    if (type == EnemyType::UpperRangedEnemy || type == EnemyType::LowerRangedEnemy) {
        return true;
    }

    for (const auto& p : players) {
        if (p.isAlive() && p.lane == lane && p.x + PLAYER_WIDTH >= x)
        {
            return true;
        }
    }

    return false;
}

void Enemy::attack() {
    resetAttackCooldown();

    if (type == EnemyType::UpperRangedEnemy) {
        enemy_arrows.push_back(EnemyArrow{ArrowType::UpperArrow, lane, x});
        return;
    }
    if (type == EnemyType::LowerRangedEnemy) {
        enemy_arrows.push_back(EnemyArrow{ArrowType::LowerArrow, lane, x});
        return;
    }

    bool ok = 0;
    for (auto& p : players) {
        if (p.lane == lane && p.x + PLAYER_WIDTH >= x) {
            p.takeDamage(damage);
            ok = 1;
        }
    }

    assert(ok && "Enemy attack called but no player is infront of the enemy\n");

}