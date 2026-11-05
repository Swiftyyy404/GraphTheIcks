#pragma once
#include <ui/RectangleRenderer.h>

class BaseRenderer {
  private:
    unsigned int home_base_texture = 0;
    unsigned int enemy_base_texture = 0;
    float home_base_aspect = 1.0f;
    float enemy_base_aspect = 1.0f;

  public:
    BaseRenderer();

    void render_bases(RectangleRenderer& rectangle_renderer);

    BaseRenderer(const BaseRenderer&) = delete;
    BaseRenderer& operator=(const BaseRenderer&) = delete;

    void exterminate();
};
