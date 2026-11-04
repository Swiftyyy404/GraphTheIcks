#pragma once

#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>

class ArrowRenderer {
  private:
    SpriteSheet player_arrow;
    SpriteSheet upper_enemy_arrow;
    SpriteSheet lower_enemy_arrow;

  public:
    ArrowRenderer();

    void render_arrows(RectangleRenderer& rectangle_renderer);
    void exterminate();

    ArrowRenderer(const ArrowRenderer&) = delete;
    ArrowRenderer& operator=(const ArrowRenderer&) = delete;
};
