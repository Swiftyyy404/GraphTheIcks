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
    status = (type == PlayerType::DefensePlayer ? PlayerStatus::STANDING : PlayerStatus::WALKING);
}

void Player::move(float dt) {
    if (!canMove()) return;

    x += dt * PLAYER_SPEED;

    if(x > ENEMY_BASE_X){
        health = 0;
    }
} 

void Player::takeDamage(int dmg) {
    health = std::max(health - dmg, 0);
}

bool Player::isAlive() const {
    return health > 0;
}

bool Player::canMove() const {
    if(!isAlive()) {
        return false;
    }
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
    if (!isAlive()) {
        return false;
    }
    if (status == PlayerStatus::DUCKING || status == PlayerStatus::JUMPING) {
        return false;
    }

    if (attackCooldown > 0.0f) {
        return false;
    }
    if (type == PlayerType::RangedPlayer) {
        for(const auto& e: enemies){
            if(e.isAlive() && e.lane == lane && e.x > x)
                return true;
        }
        return false;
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
    resetAttackCooldown();
    if (type == PlayerType::MeleePlayer && audio_manager.soundOn) {
        audio_manager.play_sound("sounds/Sword Swing.wav");
    }

    if(status != PlayerStatus::JUMPING && status != PlayerStatus::DUCKING){
        status = PlayerStatus::ATTACKING;
        statusTime = 0.0f;
    }

    if (type == PlayerType::RangedPlayer) {
        if (audio_manager.soundOn) {
            audio_manager.play_sound("sounds/Fireball Attack.wav");
        }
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

PlayerType Player::getPlayerType() const{
    return type;
}

float Player::getHealthRatio() const {
    return static_cast<float>(health) / maxHealth;
}

void Player::jump() {
    if (type == PlayerType::DefensePlayer || !isAlive() || status == PlayerStatus::JUMPING || status == PlayerStatus::DUCKING)  return;
    
    status = PlayerStatus::JUMPING;
    statusTime = 0.0f;
}

void Player::duck() {
    if (type == PlayerType::DefensePlayer || !isAlive() || status == PlayerStatus::JUMPING || status == PlayerStatus::DUCKING)  return;
    
    status = PlayerStatus::DUCKING;
    statusTime = 0.0f;
}

void Player::updateStatus(float dt) {
    const float previousStatusTime = statusTime;
    statusTime += dt;

    if (status == PlayerStatus::DYING)  return;

    if (!isAlive()) {
        setStatus(PlayerStatus::DYING);
        return;
    }

    // Crossing the release frame emits exactly once, even if an update skips frames.
    if (status == PlayerStatus::ATTACKING && type == PlayerType::RangedPlayer
        && previousStatusTime < PRINCESS_RELEASE_TIME && statusTime >= PRINCESS_RELEASE_TIME) {
        player_arrows.push_back(PlayerArrow{lane, x + PLAYER_WIDTH + PLAYER_ARROW_X_OFFSET});
    }

    float tempTime = 0.0f;
    if (status == PlayerStatus::JUMPING)
        tempTime = JUMP_DURATION;
    else if (status == PlayerStatus::DUCKING)
        tempTime = DUCK_DURATION;
    else if (status == PlayerStatus::ATTACKING)
        tempTime = ATTACK_ANIM_DURATION;

    if (statusTime < tempTime)  return;

    if(canMove())
        setStatus(PlayerStatus::WALKING);
    else
        setStatus(PlayerStatus::STANDING);
}

void Player::setStatus(PlayerStatus newStatus){
    if (status == newStatus)    return;
    status = newStatus;
    statusTime = 0.0f;
}

bool Player::isDoneDying() const {
    return status == PlayerStatus::DYING && statusTime >= DEATH_DURATION;
}
