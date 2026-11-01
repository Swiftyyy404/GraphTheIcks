#pragma once
#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>

enum class ArrowType {
  PlayerArrow,
  EnemyArrow
};
enum class ArrowHeight {
  Upper,
  Middle,
  Lower
};

class Arrow {
  private:
    ArrowType type;
    ArrowHeight height;
    int lane;
    double x;

  public:
    Arrow(ArrowType type, ArrowHeight height, int lane, float x);

    void move(float dt);
    bool is_out_of_bounds() const;

    // Returns the player hit by an enemy arrow, or nullptr when there is no hit.
    Player* has_hit_player();

    // Returns the enemy hit by a player arrow, or nullptr when there is no hit.
    Enemy* has_hit_enemy();
};