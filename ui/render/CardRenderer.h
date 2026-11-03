#pragma once
#include <ui/RectangleRenderer.h>

class CardRenderer {
  private:
    unsigned int finn_texture = 0;
    unsigned int flame_princess_texture = 0;
    unsigned int jake_texture = 0;

  public:
    CardRenderer();

    void render_cards(RectangleRenderer& rectangle_renderer);
    void exterminate();

    CardRenderer(const CardRenderer&) = delete;
    CardRenderer& operator=(const CardRenderer&) = delete;
};