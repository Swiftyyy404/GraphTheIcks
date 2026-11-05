#pragma once
#include <ui/RectangleRenderer.h>

#include <vector>

class LaneRenderer {
  private:
    std::vector<unsigned int> lane_texture;

  public:
    LaneRenderer();

    void render_lanes(RectangleRenderer& rectangle_renderer);
    void exterminate();

    LaneRenderer(const LaneRenderer&) = delete;
    LaneRenderer& operator=(const LaneRenderer&) = delete;
};