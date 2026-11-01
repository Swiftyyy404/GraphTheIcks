#pragma once
#include <CONSTANTS.h>

enum class PlayerType {
  MeleePlayer,
  RangedPlayer,
  DefensePlayer
};

enum class PlayerStatus {
  WALKING,
  ATTACKING,
  DUCKING,
  STANDING,
  JUMPING,
  DYING
};

class Player { 
  private:
    PlayerType type;

    int health;
    int maxHealth;
    float attackCooldown = 0.0f;
    int damage;

  public:
    int lane;
    float x;
    PlayerStatus status;

    Player(PlayerType type, int lane, float x = BASE_X);

    void move(float dt);
    void takeDamage(int dmg);
    bool isAlive() const;
    bool canMove() const;
    void updateAttackCooldown(float dt);
    void resetAttackCooldown();

    bool canAttack();
    void attack();
};
