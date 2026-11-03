#pragma once

class Card {
  public:
    bool selected = false;
    bool hovered = false;

    void select();
    void deselect();

    void hover();
    void unhover();
};