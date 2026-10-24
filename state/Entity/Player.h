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
    int lane;
    float x;

    int health;
    int maxHealth;

  public:
    Player(PlayerType type, int lane, float x = BASE_X);

    void move(float dt);
    void takeDamage(int amount);
    bool isAlive() const;
    bool canMove() const;
};
