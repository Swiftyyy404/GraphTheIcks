#include <ui/Renderer.h>
 

void Renderer::render() {
    lane_renderer.render_lanes(rectangle_renderer);
    player_renderer.render_players(rectangle_renderer);
}

void Renderer::exterminate() {
    rectangle_renderer.exterminate();
    lane_renderer.exterminate();
    player_renderer.exterminate();
}