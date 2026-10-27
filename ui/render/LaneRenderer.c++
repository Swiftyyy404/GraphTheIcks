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

    for (int i = 0; i < lanes.size(); i++) {
        const float y = LANES_Y + i * size;

        // draw the first tile
        rectangle_renderer.draw(x, y, size, size, start_texture);

        for (float offset = size; offset < LANE_WIDTH - size; offset += size) {
            rectangle_renderer.draw(x + offset, y, size, size, middle_texture);
        }

        // draw the last tile
        rectangle_renderer.draw(x + LANE_WIDTH - size, y,size, size, end_texture);
    }
}


void LaneRenderer::exterminate() {
    glDeleteTextures(1, &start_texture);
    glDeleteTextures(1, &middle_texture);
    glDeleteTextures(1, &end_texture);
}

