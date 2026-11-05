#include <ui/Renderer.h>
 

void Renderer::render() {
    lane_renderer.render_lanes(rectangle_renderer);
    coin_renderer.render_coins(rectangle_renderer);
    player_renderer.render_players(rectangle_renderer);
    enemy_renderer.render_enemies(rectangle_renderer);
    card_renderer.render_cards(rectangle_renderer);
}

void Renderer::exterminate() {
    rectangle_renderer.exterminate();
    lane_renderer.exterminate();
    player_renderer.exterminate();
    enemy_renderer.exterminate();
    card_renderer.exterminate();
    coin_renderer.exterminate();
    text_regular.exterminate();
    text_bold.exterminate();
}
