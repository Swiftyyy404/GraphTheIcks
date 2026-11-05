#pragma once
#include <ui/RectangleRenderer.h>

class CardRenderer {
  private:
    unsigned int finn_texture = 0;
    unsigned int flame_princess_texture = 0;
    unsigned int jake_texture = 0;

  public:
    CardRenderer();

    void render_cards(RectangleRenderer& rectangle_renderer, float y_offset = 0.0f);

    CardRenderer(const CardRenderer&) = delete;
    CardRenderer& operator=(const CardRenderer&) = delete;

    void exterminate();
};