#include <glad/gl.h>

#include <ui/render/LaneRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>

LaneRenderer::LaneRenderer() {
    try {
        lane_texture.resize(4);

        lane_texture[0] = load_texture("sprites/background/LANE1.png");
        lane_texture[1] = load_texture("sprites/background/LANE2.png");
        lane_texture[2] = load_texture("sprites/background/LANE3.png");
        lane_texture[3] = load_texture("sprites/background/LANE4.png");
    } catch (...) {
        exterminate();
        throw;
    }
}

void LaneRenderer::render_lanes(RectangleRenderer& rectangle_renderer) {
    const glm::vec4 normal_color(1.0f);
    const glm::vec4 hover_color(1.25f, 1.25f, 1.25f, 1.0f);
    const glm::vec4 select_color(1.4f, 1.2f, 0.7f, 1.0f);
    
    for (int i = 0; i < NUM_LANES; i++) {
        glm::vec4 col = normal_color;

        if (lanes[i].selected) {
            col = select_color;
        } else if (lanes[i].hovered) {
            col = hover_color;
        }

        float x = _LANES_X[i];
        float y = _LANES_Y[i];

        float width = _LANE_WIDTH[i];
        float height = _LANE_HEIGHT[i];

        rectangle_renderer.draw(x, y, width, height, lane_texture[i], col);
    }
}


void LaneRenderer::exterminate() {
    for (int i = 0; i < 4; i++) {
        glDeleteTextures(1, &lane_texture[i]);
    }
}
