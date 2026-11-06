#pragma once
#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>

class FlagRenderer {
  private:
    SpriteSheet flag;

  public:
    FlagRenderer();

    void render_flag(RectangleRenderer& rectangle_renderer);

    FlagRenderer(const FlagRenderer&) = delete;
    FlagRenderer& operator=(const FlagRenderer&) = delete;

    void exterminate();
};
