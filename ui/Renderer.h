#pragma once

#include <ui/render/LaneRenderer.h>
#include <ui/RectangleRenderer.h>
#include <ui/render/PlayerRenderer.h>
#include <ui/render/EnemyRenderer.h>
#include <ui/render/CardRenderer.h>
#include <ui/render/CoinRenderer.h>
#include <ui/TextRenderer.h>

class Renderer {
  private:
    RectangleRenderer rectangle_renderer;
    LaneRenderer lane_renderer;
    PlayerRenderer player_renderer;
    EnemyRenderer enemy_renderer;
    CardRenderer card_renderer;
    CoinRenderer coin_renderer;
    TextRenderer text_regular{"fonts/PixelifySans-Regular.ttf", 32.0f};
    TextRenderer text_bold{"fonts/PixelifySans-Bold.ttf", 32.0f};
  public:
    void render();
    void exterminate();
  };
