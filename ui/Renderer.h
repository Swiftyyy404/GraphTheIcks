#pragma once

#include <ui/render/LaneRenderer.h>
#include <ui/render/CloudRenderer.h>
#include <ui/render/UnicornRenderer.h>
#include <ui/render/FlagRenderer.h>
#include <ui/render/BaseRenderer.h>
#include <ui/RectangleRenderer.h>
#include <ui/render/PlayerRenderer.h>
#include <ui/render/EnemyRenderer.h>
#include <ui/render/CardRenderer.h>
#include <ui/render/CoinRenderer.h>
#include <ui/render/CoinCardRenderer.h>
#include <ui/TextRenderer.h>
#include <ui/render/ArrowRenderer.h>
#include <ui/render/CutsceneRenderer.h>
#include <ui/MenuManager.h>

#include <State.h>

class Renderer {
  private:
    unsigned int background_texture = 0;
    RectangleRenderer rectangle_renderer;
    LaneRenderer lane_renderer;
    CloudRenderer cloud_renderer;
    UnicornRenderer unicorn_renderer;
    FlagRenderer flag_renderer;
    BaseRenderer base_renderer;
    PlayerRenderer player_renderer;
    EnemyRenderer enemy_renderer;
    CardRenderer card_renderer;
    CoinRenderer coin_renderer;
    CoinCardRenderer coin_card_renderer;
    TextRenderer text_regular{"fonts/PixelifySans-Regular.ttf", 32.0f};
    TextRenderer text_bold{"fonts/PixelifySans-Bold.ttf", 32.0f};
    ArrowRenderer arrow_renderer;
    CutsceneRenderer cutscene_renderer;
    MenuManager menu_manager{&text_regular};
  public:
    Renderer();
    MenuManager& get_menu_manager() { return menu_manager; }
    void render();
    void render_menu();
    void exterminate();
  };
