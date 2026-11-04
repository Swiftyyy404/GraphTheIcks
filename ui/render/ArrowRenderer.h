#pragma once

#include <ui/RectangleRenderer.h>

class ArrowRenderer {
  private:
    unsigned int player_arrow_texture = 0;
    unsigned int upper_enemy_arrow_texture = 0;
    unsigned int lower_enemy_arrow_texture = 0;

  public:
    ArrowRenderer();

    void render_arrows(RectangleRenderer& rectangle_renderer);
    void exterminate();

    ArrowRenderer(const ArrowRenderer&) = delete;
    ArrowRenderer& operator=(const ArrowRenderer&) = delete;
};