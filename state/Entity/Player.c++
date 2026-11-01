#include <CONSTANTS.h>
#include <algorithm>
#include <State.h>


Player::Player(PlayerType _type, int _lane, float _x) {
    type = _type;
    lane = _lane;
    x = _x;

    health = maxHealth = (type == PlayerType::DefensePlayer ? 7 : 5);
}

void Player::move(float dt) {
    if (!canMove()) return;

    x += dt * PLAYER_SPEED;
} 

void Player::takeDamage(int dmg) {
    health = std::max(health - dmg, 0);
}

bool Player::isAlive() const {
    return health > 0;
}

bool Player::canMove() const {
    if (type == PlayerType::DefensePlayer) {
        return false;
    }

    for (const auto& e : enemies) {
        if (e.lane == lane && x + PLAYER_WIDTH >= e.x) {
            return false;
        }
    }

    return true;
}

int Player::attackDamage() const {
    return type == PlayerType::DefensePlayer ? 0 : 1;
}

void Player::updateAttackCooldown(float dt) {
    attackCooldown = std::max(attackCooldown - dt, 0.0f);
}

bool Player::canAttack() const {
    return attackCooldown <= 0.0f && attackDamage() > 0;
}

void Player::resetAttackCooldown() {
    attackCooldown = ATTACK_INTERVAL;
}