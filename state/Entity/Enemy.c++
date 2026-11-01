#include "Enemy.h"
#include "State.h"

#include <algorithm>

Enemy::Enemy(EnemyType _type, int _lane) {
    type = _type;
    lane  = _lane;
    x = ENEMY_BASE_X;
    health = maxHealth = (type == EnemyType::MeleeEnemy ? 7 : 5);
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
        if (p.lane == lane && p.x + PLAYER_WIDTH >= x) {
            return false;
        }
    }

    return true;
}

int Enemy::attackDamage() const {
    return type == EnemyType::MeleeEnemy ? 2 : 1;
}

void Enemy::updateAttackCooldown(float dt) {
    attackCooldown = std::max(attackCooldown - dt, 0.0f);
}

bool Enemy::canAttack() const {
    return attackCooldown <= 0.0f;
}

void Enemy::resetAttackCooldown() {
    attackCooldown = ATTACK_INTERVAL;
}