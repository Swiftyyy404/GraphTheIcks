#include <ui/Renderer.h>
#include <glad/gl.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>
#include <string>

Renderer::Renderer() {
    background_texture = load_texture("sprites/background/BACKGROUND.png");
}

void Renderer::render() {
    if (state == CUTSCENE) {
        cutscene_renderer.render(rectangle_renderer, cutscene_time);
        return;
    }

    rectangle_renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, background_texture);
    cloud_renderer.render_clouds(rectangle_renderer);
    unicorn_renderer.render_unicorn(rectangle_renderer);
    base_renderer.render_bases(rectangle_renderer);
    flag_renderer.render_flag(rectangle_renderer);

    if (state == PLAY || state == PAUSE || state == WIN || state == LOSE || (state == SETTINGS && settings_return_state == PAUSE)) {
        lane_renderer.render_lanes(rectangle_renderer);
        base_renderer.render_fence(rectangle_renderer);
        coin_renderer.render_coins(rectangle_renderer);
        player_renderer.render_players(rectangle_renderer);
        enemy_renderer.render_enemies(rectangle_renderer);
        arrow_renderer.render_arrows(rectangle_renderer);
        card_renderer.render_cards(rectangle_renderer, CutsceneRenderer::card_slide_offset(cutscene_time));
        coin_card_renderer.render_coin_card(rectangle_renderer, text_bold);

        if(state == PLAY && wave_manager.is_in_break() && wave_manager.get_current_wave() >= 1) {
            std::string msg = "Wave " + std::to_string(wave_manager.get_current_wave()) + "  Completed";
            float x = (SCREEN_WIDTH - text_bold.measureWidth(msg.c_str())) /2.0f;
            float y = SCREEN_HEIGHT * 0.75f;
            text_bold.draw(rectangle_renderer, msg.c_str(), x+2, y-2, glm::vec4(0.1f, 0.4f, 0.1f, 1.0f)); //dark green shadow
            text_bold.draw(rectangle_renderer, msg.c_str(), x, y, glm::vec4(1.0f, 1.0f, 1.0f, 1.0f)); // white text
        }

        if (cutscene_time < CUTSCENE_END) {
            cutscene_renderer.render_handoff(rectangle_renderer, cutscene_time);
        }
    }

    render_menu();
}

void Renderer::render_menu() {
    if (state == HOME)
        menu_manager.drawMainMenu(rectangle_renderer);
    else if (state == SETTINGS)
        menu_manager.drawSettings(rectangle_renderer);
    else if (state == PAUSE)
        menu_manager.drawPause(rectangle_renderer);
    else if (state == WIN || state == LOSE)
        menu_manager.drawGameOver(rectangle_renderer, state == WIN);
}

void Renderer::exterminate() {
    glDeleteTextures(1, &background_texture);
    rectangle_renderer.exterminate();
    lane_renderer.exterminate();
    cloud_renderer.exterminate();
    unicorn_renderer.exterminate();
    flag_renderer.exterminate();
    base_renderer.exterminate();
    player_renderer.exterminate();
    enemy_renderer.exterminate();
    card_renderer.exterminate();
    coin_renderer.exterminate();
    coin_card_renderer.exterminate();

    menu_manager.set_text_renderer(nullptr);

    text_regular.exterminate();
    text_bold.exterminate();
    arrow_renderer.exterminate();
    cutscene_renderer.exterminate();
}
