#pragma once

#include <ui/render/LaneRenderer.h>
#include <ui/RectangleRenderer.h>

class Renderer {
  private:
    RectangleRenderer rectangle_renderer;
    
    LaneRenderer lane_renderer;
  public:
    void render();
    void exterminate();
  };