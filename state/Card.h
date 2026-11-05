#pragma once
#include <CONSTANTS.h>

class Card {
  private:
    int cost;

  public:
    bool buyable = false;
    bool selected = false;
    bool hovered = false;

    Card(int cost = MELEE_PLAYER_COST);
    int getCost() const;
    void updateBuyable(int coins, bool allowed = true);

    void select();
    void deselect();

    void hover();
    void unhover();
};
