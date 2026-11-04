#pragma once
#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>

enum class ArrowType {
  UpperArrow,
  LowerArrow
};

class EnemyArrow {
  private:
    ArrowType type;
    int lane;
    float x;
    bool passing_through = false;

  public:
    EnemyArrow(ArrowType type, int lane, float x);

    void move(float dt);
    bool is_out_of_bounds() const;

    // returns nullptr if the arrow has not hit a player, otherwise return the Player it has hit 
    Player* has_hit_player();  

    // player takes damage, and delete the arrow
    void hit_player();

    int get_lane() const;

    float get_x() const;

    ArrowType get_arrow_type() const;
};

