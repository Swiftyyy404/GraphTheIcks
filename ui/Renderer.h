#pragma once

#include <ui/render/LaneRenderer.h>
#include <ui/RectangleRenderer.h>
#include <ui/render/PlayerRenderer.h>

class Renderer {
  private:
    RectangleRenderer rectangle_renderer;
    LaneRenderer lane_renderer;
    PlayerRenderer player_renderer;

  public:
    void render();
    void exterminate();
  };