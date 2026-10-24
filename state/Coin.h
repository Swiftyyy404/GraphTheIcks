#pragma once
class Coin {
   public:
    int lane;
    float x;

    Coin(int lane, float x);

    // returns if there exists a player that can collect the coin 
    bool canBeCollected();

    // increment the value of the coin count and remove the coin from our coins set
    void collect();
};