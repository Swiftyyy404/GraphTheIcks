#pragma once
#include <ui/RectangleRenderer.h>

class LaneRenderer {
  private:
    unsigned int texture = 0;

  public:
    LaneRenderer();

    void render_lanes(RectangleRenderer& rectangle_renderer);
    void exterminate();

    LaneRenderer(const LaneRenderer&) = delete;
    LaneRenderer& operator=(const LaneRenderer&) = delete;
};