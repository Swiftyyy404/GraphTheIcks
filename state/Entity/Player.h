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
    int damage;

  public:
    int lane;
    float x;

    Player(PlayerType type, int lane, float x = BASE_X);

    void move(float dt);
    void takeDamage(int dmg);
    bool isAlive() const;
    bool canMove() const;

    bool canAttack();
    void attack();
};
