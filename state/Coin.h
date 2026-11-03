#pragma once
class Coin {
   public:
    int lane;
    float x;

    float statusTime = 0.0f;

    Coin(int lane, float x);

    // returns if there exists a player that can collect the coin 
    bool canBeCollected();

    // increment the value of the coin count and remove the coin from our coins set
    void collect();

    void updateStatus(float dt);
};