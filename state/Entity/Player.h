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

    void setStatus(PlayerStatus newStatus);

  public : 
    int lane;
    float x;
    PlayerStatus status = PlayerStatus::WALKING;
    float statusTime = 0.0f; //picks animation frame

    Player(PlayerType type, int lane, float x = BASE_X);

    void move(float dt);
    void takeDamage(int dmg);
    bool isAlive() const;
    bool canMove() const;
    void updateAttackCooldown(float dt);
    void resetAttackCooldown();

    bool canAttack();
    void attack();

    PlayerType getPlayerType() const;
    float getHealthRatio() const;
    void jump();
    void duck();
    void updateStatus(float dt); // call once each frame
    bool isDoneDying() const; //when it returns true, player can be removed from players vector
    void setStatus(PlayerStatus newStatus);
};
