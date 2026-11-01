#pragma once
#include <state/Entity/Enemy.h>


class PlayerArrow {
  private:
    int lane;
    double x;

  public:
    PlayerArrow(int lane, float x);

    void move(float dt);

    // returns nullptr if the arrow has not hit a enemy, otherwise return the Enemy it has hit 
    Enemy* has_hit_enemy();  

    // enemy takes damage, and delete the arrow
    void hit_enemy();
};