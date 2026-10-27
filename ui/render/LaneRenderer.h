#pragma once
#include <ui/RectangleRenderer.h>

class LaneRenderer {
  private:
    unsigned int start_texture = 0;
    unsigned int middle_texture = 0;
    unsigned int end_texture = 0;

  public:
    LaneRenderer();

    void render_lanes(RectangleRenderer& rectangle_renderer);
    void exterminate();

    LaneRenderer(const LaneRenderer&) = delete;
    LaneRenderer& operator=(const LaneRenderer&) = delete;
};