#include <CONSTANTS.h>
#include <algorithm>
#include <State.h>
#include <cassert>


Player::Player(PlayerType _type, int _lane, float _x) {
    type = _type;
    lane = _lane;
    x = _x;

    health = maxHealth = (type == PlayerType::DefensePlayer ? 7 : 5);
    damage = (type == PlayerType::DefensePlayer ? 0 : 1);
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


void Player::updateAttackCooldown(float dt) {
    attackCooldown = std::max(attackCooldown - dt, 0.0f);
}


void Player::resetAttackCooldown() {
     attackCooldown = ATTACK_INTERVAL;
}
   
bool Player::canAttack() {
    if (attackCooldown > 0.0f) {
        return false;
    }
    if (type == PlayerType::RangedPlayer) {
        return true;
    }
    if (type == PlayerType::DefensePlayer) {
        return false;
    }

    for (const auto& e : enemies) {
        if (e.lane == lane && x + PLAYER_WIDTH >= e.x) {
            return true;
        }
    }

    return false;
}

void Player::attack() {
    if (type == PlayerType::RangedPlayer) {
        player_arrows.push_back(PlayerArrow{lane, x});
        return;
    }

    assert(type == PlayerType::MeleePlayer && "Defensive players cannot attack");

    bool ok = 0;
    for (auto& e : enemies) {
        if (e.lane == lane && x + PLAYER_WIDTH >= e.x) {
            e.takeDamage(damage);
            ok = 1;
        }
    }

    assert(ok && "Player attack called but no enemy is infront of the player\n");
}