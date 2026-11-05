#pragma once
#include <ui/RectangleRenderer.h>
#include <ui/TextRenderer.h>

class CoinCardRenderer {
  private:
    unsigned int coin_texture = 0;

  public:
    CoinCardRenderer();

    void render_coin_card(RectangleRenderer& rectangle_renderer, TextRenderer& text_renderer);

    CoinCardRenderer(const CoinCardRenderer&) = delete;
    CoinCardRenderer& operator=(const CoinCardRenderer&) = delete;

    void exterminate();
};
