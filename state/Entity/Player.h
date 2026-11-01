#pragma once
#include <CONSTANTS.h>

enum class PlayerType {
  MeleePlayer,
  RangedPlayer,
  DefensePlayer
};
class Player { 
  private:
    PlayerType type;

    int health;
    int maxHealth;
    float attackCooldown = 0.0f;

  public:
    int lane;
    float x;

    Player(PlayerType type, int lane, float x = BASE_X);

    void move(float dt);
    void takeDamage(int dmg);
    bool isAlive() const;
    bool canMove() const;
    int attackDamage() const;
    void updateAttackCooldown(float dt);
    bool canAttack() const;
    void resetAttackCooldown();
};
