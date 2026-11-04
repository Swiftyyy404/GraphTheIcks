#include <glad/gl.h>

#include <ui/render/LaneRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>

LaneRenderer::LaneRenderer() {
    try {
        texture = load_texture("sprites/background/LANE.png");
    } catch (...) {
        exterminate();
        throw;
    }
}

void LaneRenderer::render_lanes(RectangleRenderer& rectangle_renderer) {
    const glm::vec4 normal_color(1.0f);
    const glm::vec4 hover_color(1.25f, 1.25f, 1.25f, 1.0f);
    const glm::vec4 select_color(1.4f, 1.2f, 0.7f, 1.0f);
    
    for (int i = 0; i < lanes.size(); i++) {
        const float y = LANES_Y + i * LANE_HEIGHT;

        const glm::vec4 col = (lanes[i].selected ? select_color : lanes[i].hovered ? hover_color : normal_color);
        rectangle_renderer.draw(LANES_X, y, LANE_WIDTH, LANE_HEIGHT, texture, col);
    }
}


void LaneRenderer::exterminate() {
    glDeleteTextures(1, &texture);
}

