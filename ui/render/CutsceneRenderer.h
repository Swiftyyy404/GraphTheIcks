#pragma once
#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>
#include <ui/TextRenderer.h>

// a sprite sheet + where the character "stands" inside each frame (source pixels, bottom-left origin)
struct CutsceneSprite {
    SpriteSheet sheet;
    float ref_height = 1; // source pixels that should map to the requested on-screen height
    float anchor_x = 0;   // x inside a frame that is placed at the requested x
    float ground_y = 0;   // y inside a frame that is placed at the requested y (the feet)
};

class CutsceneRenderer {
  private:
    unsigned int background_texture = 0;
    unsigned int cloud_textures[2] = {0, 0};
    unsigned int flag_texture = 0;

    CutsceneSprite finn_jump;
    CutsceneSprite finn_attack;
    CutsceneSprite ice_king_fly;
    CutsceneSprite ice_king_attack;
    CutsceneSprite penguin_walk;
    CutsceneSprite ice_bolt;
    CutsceneSprite ice_bolt_hit;

    TextRenderer text_regular{"fonts/PixelifySans-Regular.ttf", 38.0f};
    TextRenderer text_bold{"fonts/PixelifySans-Bold.ttf", 38.0f};

    void draw_sky(RectangleRenderer &rr, float t);
    void draw_characters(RectangleRenderer &rr, float t);
    void draw_effects(RectangleRenderer &rr, float t);
    void draw_subtitles(RectangleRenderer &rr, float t);

  public:
    CutsceneRenderer();
    void exterminate();

    CutsceneRenderer(const CutsceneRenderer &) = delete;
    CutsceneRenderer &operator=(const CutsceneRenderer &) = delete;

    void render(RectangleRenderer &rr, float t); 
    void render_handoff(RectangleRenderer &rr, float t);

    static float card_slide_offset(float t); // use when you render cards so that cards slide (betgeeb el vertical offset)
};
