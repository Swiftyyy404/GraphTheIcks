#include <ui/Renderer.h>
#include <glad/gl.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>

Renderer::Renderer() {
    background_texture = load_texture("sprites/background/BACKGROUND.png");
}

void Renderer::render() {
    rectangle_renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, background_texture);

    if (state == PLAY || state == PAUSE) {
        lane_renderer.render_lanes(rectangle_renderer);
        coin_renderer.render_coins(rectangle_renderer);
        player_renderer.render_players(rectangle_renderer);
        enemy_renderer.render_enemies(rectangle_renderer);
        arrow_renderer.render_arrows(rectangle_renderer);
        card_renderer.render_cards(rectangle_renderer);
    }

    render_menu();
}

void Renderer::render_menu() {
    if (state == HOME) {
        menu_manager.drawMainMenu();
    } else if (state == WIN || state == LOSE) {
        menu_manager.drawGameOver(state == WIN);
    }
}

void Renderer::exterminate() {
    glDeleteTextures(1, &background_texture);
    rectangle_renderer.exterminate();
    lane_renderer.exterminate();
    player_renderer.exterminate();
    enemy_renderer.exterminate();
    card_renderer.exterminate();
    coin_renderer.exterminate();

    menu_manager.set_text_renderer(nullptr);

    text_regular.exterminate();
    text_bold.exterminate();
    arrow_renderer.exterminate();
}