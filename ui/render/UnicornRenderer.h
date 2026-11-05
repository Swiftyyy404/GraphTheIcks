#pragma once
#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>

class UnicornRenderer {
  private:
    SpriteSheet unicorn;

  public:
    UnicornRenderer();

    void render_unicorn(RectangleRenderer& rectangle_renderer);

    UnicornRenderer(const UnicornRenderer&) = delete;
    UnicornRenderer& operator=(const UnicornRenderer&) = delete;

    void exterminate();
};
