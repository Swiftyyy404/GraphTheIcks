#include "Enemy.h"
#include "State.h"
#include "state/EnemyArrow.h"
#include <algorithm>
#include <cassert>
#include <random>

Enemy::Enemy(EnemyType _type, int _lane) {
    type = _type;
    lane  = _lane;
    x = ENEMY_BASE_X;
    health = maxHealth = (type == EnemyType::MeleeEnemy ? 7 : 5);
    damage = (type == EnemyType::MeleeEnemy ? 2 : 1);
    status = EnemyStatus::WALKING;
    statusTime = 0.0f;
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
    if (!isAlive()) {
        return false;
    } 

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
    static std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> jitter(-ENEMY_ATTACK_JITTER, ENEMY_ATTACK_JITTER);

    float base = (type == EnemyType::MeleeEnemy) ? ATTACK_INTERVAL : ENEMY_ATTACK_INTERVAL;
    attackCooldown = base + jitter(rng);
}

bool Enemy::canAttack() {
    if (!isAlive()) {
        return false;
    }
    if (attackCooldown > 0.0f) {
        return false;
    }
    if (type == EnemyType::UpperRangedEnemy || type == EnemyType::LowerRangedEnemy) {
        for (const auto& p : players){
            if(p.isAlive() && p.lane == lane && p.x < x)
                return true;
        }
        return false;
    }

    for (const auto& p : players) {
        if (p.isAlive() && p.lane == lane && p.x + PLAYER_WIDTH >= x) {
            return true;
        }
    }

    return false;
}

void Enemy::attack() {
    resetAttackCooldown();

    if (type == EnemyType::MeleeEnemy && audio_manager.soundOn) {
        audio_manager.play_sound("sounds/Sword Swing.wav");
    }

    if (type == EnemyType::UpperRangedEnemy || type == EnemyType::LowerRangedEnemy) {
        setStatus(EnemyStatus::ATTACKING);
        if (audio_manager.soundOn) {
            audio_manager.play_sound("sounds/Throw.mp3");
        }
        return;
    }

    bool ok = 0;
    for (auto& p : players) {
        if (p.lane == lane && p.x + PLAYER_WIDTH >= x) {
            p.takeDamage(damage);
            ok = 1;
        }
    }

    if (ok) {
        setStatus(EnemyStatus::ATTACKING);
    }

    assert(ok && "Enemy attack called but no player is infront of the enemy\n");
}

void Enemy::updateStatus(float dt) {
    const float previousStatusTime = statusTime;
    statusTime += dt;

    if (status == EnemyStatus::DYING) return;
    if (!isAlive()) {
        setStatus(EnemyStatus::DYING);
        return;
    }

    if (status == EnemyStatus::ATTACKING) {
        if (type == EnemyType::UpperRangedEnemy
            && previousStatusTime < ICE_KING_RELEASE_TIME && statusTime >= ICE_KING_RELEASE_TIME) {
            enemy_arrows.push_back(EnemyArrow{ArrowType::UpperArrow, lane, x - ENEMY_ARROW_X_OFFSET});
        } else if (type == EnemyType::LowerRangedEnemy
            && previousStatusTime < PENGUIN_RELEASE_TIME && statusTime >= PENGUIN_RELEASE_TIME) {
            enemy_arrows.push_back(EnemyArrow{ArrowType::LowerArrow, lane, x - ENEMY_ARROW_X_OFFSET});
        }
    }

    float tempTime = 0.0f;
    if (status == EnemyStatus::ATTACKING)
        tempTime = ATTACK_ANIM_DURATION;

    if (statusTime < tempTime) return;

    if (canMove())
        setStatus(EnemyStatus::WALKING);
    else
        setStatus(EnemyStatus::STANDING);
}

bool Enemy::isDoneDying() const {
    return status == EnemyStatus::DYING && statusTime >= DEATH_DURATION;
}

float Enemy::getHealthRatio() const {
    return static_cast<float>(health) / maxHealth;
}

EnemyType Enemy::getEnemyType() const {
    return type;
}

void Enemy::setStatus(EnemyStatus newStatus){
    if (status == newStatus)    return;
    status = newStatus;
    statusTime = 0.0f;
}
