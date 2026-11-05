#pragma once
#include <ui/RectangleRenderer.h>

class CloudRenderer {
  private:
    unsigned int cloud_texture = 0;
    float cloud_aspect = 1.0f;

  public:
    CloudRenderer();

    void render_clouds(RectangleRenderer& rectangle_renderer);

    CloudRenderer(const CloudRenderer&) = delete;
    CloudRenderer& operator=(const CloudRenderer&) = delete;

    void exterminate();
};
