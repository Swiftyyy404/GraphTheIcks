#pragma once

#include <ui/render/LaneRenderer.h>
#include <ui/RectangleRenderer.h>
#include <ui/render/PlayerRenderer.h>
#include <ui/render/EnemyRenderer.h>
#include <ui/render/CardRenderer.h>
#include <ui/render/CoinRenderer.h>

class Renderer {
  private:
    RectangleRenderer rectangle_renderer;
    LaneRenderer lane_renderer;
    PlayerRenderer player_renderer;
    EnemyRenderer enemy_renderer;
    CardRenderer card_renderer;
    CoinRenderer coin_renderer;
  public:
    void render();
    void exterminate();
  };
