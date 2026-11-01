#pragma once
#include <state/Entity/Player.h>

enum class ArrowType {
  UpperArrow,
  LowerArrow
};

class EnemyArrow {
  private:
    ArrowType type;
    int lane;
    double x;

  public:
    EnemyArrow(ArrowType type, int lane, float x);

    void move(float dt);

    // returns nullptr if the arrow has not hit a player, otherwise return the Player it has hit 
    Player* has_hit_player();  

    // player takes damage, and delete the arrow
    void hit_player();
};