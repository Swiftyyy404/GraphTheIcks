#pragma once
#include <state/Entity/Enemy.h>


class PlayerArrow {
  private:
    int lane;
    float x;
    bool exploding = false;
    float explosion_time = 0.0f;

  public:
    PlayerArrow(int lane, float x);

    void move(float dt);
    bool is_out_of_bounds() const;

    // returns nullptr if the arrow has not hit a enemy, otherwise return the Enemy it has hit 
    Enemy* has_hit_enemy();  

    // enemy takes damage, and delete the arrow
    void hit_enemy();


    int get_lane() const;

    float get_x() const;

    bool is_exploding() const;
    bool is_done_exploding() const;
    float get_explosion_time() const;
};