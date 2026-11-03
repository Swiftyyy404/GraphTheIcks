#pragma once

#include <ui/SpriteSheet.h>
#include <ui/RectangleRenderer.h>

class CoinRenderer {
    SpriteSheet coin;

public:
    CoinRenderer();
    void render_coins(RectangleRenderer& rectangle_renderer);
    void exterminate();

    CoinRenderer(const CoinRenderer&) = delete;
    CoinRenderer& operator=(const CoinRenderer&) = delete;
};
