#include <glad/gl.h>

#include <ui/render/LaneRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>

LaneRenderer::LaneRenderer() {
    try {
        start_texture = load_texture("sprites/tiles/START_TILE.png");
        middle_texture = load_texture("sprites/tiles/MIDDLE_TILE.png");
        end_texture = load_texture("sprites/tiles/END_TILE.png");
    } catch (...) {
        exterminate();
        throw;
    }
}

void LaneRenderer::render_lanes(RectangleRenderer& rectangle_renderer) {
    const float size = LANE_HEIGHT;
    const float x = LANES_X;

    const glm::vec4 normal_color(1.0f);
    const glm::vec4 hover_color(1.25f, 1.25f, 1.25f, 1.0f);
    const glm::vec4 select_color(1.4f, 1.2f, 0.7f, 1.0f);
    
    for (int i = 0; i < lanes.size(); i++) {
        const float y = LANES_Y + i * size;

        const glm::vec4 col = (lanes[i].selected ? select_color : lanes[i].hovered ? hover_color : normal_color);

        // draw the first tile
        rectangle_renderer.draw(x, y, size, size, start_texture, col);

        for (float offset = size; offset < LANE_WIDTH - size; offset += size) {
            rectangle_renderer.draw(x + offset, y, size, size, middle_texture, col);
        }

        // draw the last tile
        rectangle_renderer.draw(x + LANE_WIDTH - size, y,size, size, end_texture, col);
    }
}


void LaneRenderer::exterminate() {
    glDeleteTextures(1, &start_texture);
    glDeleteTextures(1, &middle_texture);
    glDeleteTextures(1, &end_texture);
}

