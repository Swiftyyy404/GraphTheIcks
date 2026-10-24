#pragma once
#include <state/Entity/Player.h>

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

    // returns nullptr if the arrow has not hit a player, otherwise return the Player it has hit 
    Player* has_hit_player();  
};