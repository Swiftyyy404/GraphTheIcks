#pragma once
class Lane {
  public:
    bool selected = false;
    bool hovered = false;

    void select();
    void deselect();

    void hover();
    void unhover();
};