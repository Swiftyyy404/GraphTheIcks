#include <ui/MenuManager.h>
#include <State.h>
#include <CONSTANTS.h>
#include <transition/Transition.h>
#include <ui/TextRenderer.h>
#include <ui/RectangleRenderer.h>
#include <cstdlib>
#include <string>

#define BUTTON_W 360.0f
#define BUTTON_H 70.0f
#define BUTTON_X ((SCREEN_WIDTH - BUTTON_W) / 2.0f)
#define CAP_HEIGHT 22.0f // height of capital letters at 32px font

static MenuButton make_button(const char* text, float y, std::function<void()> onClick) {
    return MenuButton{text, {BUTTON_X, y}, {BUTTON_W, BUTTON_H}, false, onClick};
}

static void draw_centered(TextRenderer& text, RectangleRenderer& r, const std::string& s, float y, glm::vec4 color = glm::vec4(1.0f)) {
    float x = (SCREEN_WIDTH - text.measureWidth(s.c_str())) / 2.0f;
    text.draw(r, s.c_str(), x, y, color);
}

static void draw_button(TextRenderer& text, RectangleRenderer& r, const MenuButton& b) {
    glm::vec4 border = b.isHovered ? glm::vec4(1.0f) : glm::vec4(0.6f, 0.6f, 0.6f, 1.0f);
    glm::vec4 fill = b.isHovered ? glm::vec4(0.25f, 0.45f, 0.8f, 1.0f) : glm::vec4(0.12f, 0.15f, 0.25f, 0.9f);

    r.draw(b.position.x - 3, b.position.y - 3, b.size.x + 6, b.size.y + 6, 0, border);
    r.draw(b.position.x, b.position.y, b.size.x, b.size.y, 0, fill);

    float x = b.position.x + (b.size.x - text.measureWidth(b.text.c_str())) / 2.0f;
    float y = b.position.y + (b.size.y - CAP_HEIGHT) / 2.0f;
    text.draw(r, b.text.c_str(), x, y);
}

static void restart() {
    reset_game();
    cutscene_time = CUTSCENE_HANDOFF; // skip cutscene, only fade + cards slide
    state = PLAY;
}

static void go_home() {
    reset_game();
    state = HOME;
}

MenuManager::MenuManager(TextRenderer* tr) {
    textRenderer = tr;
    reset();
}

void MenuManager::reset() {
    mainMenuItems = {
        make_button("START GAME", 450, []{ reset_game(); state = CUTSCENE; }),
        make_button("SOUND SETTINGS", 350, []{ settings_return_state = HOME; state = SETTINGS; }),
        make_button("EXIT", 250, []{ exit(0); }),
    };

    settingsItems = {
        make_button("SOUND: ON", 690, []
                    {
            if (audio_manager.soundOn) audio_manager.setSoundOff();
            else                       audio_manager.setSoundOn(); }),
        make_button("MUSIC: ON", 605, []
                    {
            if (audio_manager.musicOn) audio_manager.setMusicOff();
            else                       audio_manager.setMusicOn(); }),
        make_button("SOUND VOLUME -", 520, []{
            audio_manager.setSoundVolume(audio_manager.soundVolume - 10); }),
        make_button("SOUND VOLUME +", 435, []{
            audio_manager.setSoundVolume(audio_manager.soundVolume + 10); }),
        make_button("MUSIC VOLUME -", 350, []{
            audio_manager.setMusicVolume(audio_manager.musicVolume - 10); }),
        make_button("MUSIC VOLUME +", 265, []{
            audio_manager.setMusicVolume(audio_manager.musicVolume + 10); }),
        make_button("Next Track", 180, []{ audio_manager.nextTrack(); }),
        make_button("BACK", 95, []{ state = settings_return_state; }),
    };

    gameOverItems = {
        make_button("PLAY AGAIN", 420, restart),
        make_button("MAIN MENU", 320, go_home),
    };

    pauseItems = {
        make_button("RESUME", 500, []{ state = PLAY; }),
        make_button("SOUND SETTING", 400, []{settings_return_state = PAUSE; state = SETTINGS; }),
        make_button("RESTART", 300, restart),
        make_button("MAIN MENU", 200, go_home),
    };
}

std::vector<MenuButton>* MenuManager::current_buttons() {
    if (state == HOME) return &mainMenuItems;
    if (state == PAUSE) return &pauseItems;
    if (state == WIN || state == LOSE) return &gameOverItems;
    if (state == SETTINGS) return &settingsItems;

    return nullptr;
}

void MenuManager::update(glm::vec2 mousePos) {
    auto* buttons = current_buttons();
    if (!buttons) return;

    for (auto& b : *buttons)
        b.checkHover(mousePos);
}

void MenuManager::handleClick() {
    auto* buttons = current_buttons();
    if (!buttons) return;

    for (auto& b : *buttons) {
        if (b.isHovered) {
            if (audio_manager.soundOn) {
                audio_manager.play_sound("sounds/Button Click.wav");
            }
            b.onClick();
            return;
        }
    }
}

void MenuManager::drawMainMenu(RectangleRenderer& renderer) {
    if (!textRenderer) return;

    renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0, 0, 0, 0.35f));
    draw_centered(*textRenderer, renderer, gameTitle, 700);

    for (auto& b : mainMenuItems)
        draw_button(*textRenderer, renderer, b);
}

void MenuManager::drawGameOver(RectangleRenderer& renderer, bool won) {
    if (!textRenderer) 
        return;

    renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0, 0, 0, 0.6f));

    if (won) 
        draw_centered(*textRenderer, renderer, "VICTORY!", 600, glm::vec4(1.0f, 0.84f, 0.0f, 1.0f));
    else     
        draw_centered(*textRenderer, renderer, "GAME OVER", 600, glm::vec4(1.0f, 0.2f, 0.2f, 1.0f));

    for (auto& b : gameOverItems)
        draw_button(*textRenderer, renderer, b);
}

void MenuManager::drawPause(RectangleRenderer& renderer) {
    if (!textRenderer) 
        return;

    renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0, 0, 0, 0.55f));
    draw_centered(*textRenderer, renderer, "PAUSED", 680);

    int secs = (int)current_time;
    int mins = secs/60;
    int s = secs % 60;

    std::string info = "TIME " + std::string(mins < 10 ? "0" : "") + std::to_string(mins) +
                        ":" + std::string(s < 10 ? "0" : "") + std::to_string(s) + 
                        "   WAVE " + std::to_string(wave_manager.get_current_wave()) + "/" + std::to_string(NUM_WAVES);

    draw_centered(*textRenderer, renderer, info, 610, glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));

    for (auto& b : pauseItems)
        draw_button(*textRenderer, renderer, b);
}

void MenuManager::drawSettings(RectangleRenderer &renderer) {
    if (!textRenderer)
        return;

    renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0, 0, 0, 0.55f));
    draw_centered(*textRenderer, renderer, "SETTINGS", 850);

    const std::string soundLevel = audio_manager.soundOn
        ? std::to_string(audio_manager.soundVolume) + "%" : "OFF";
    const std::string musicLevel = audio_manager.musicOn
        ? std::to_string(audio_manager.musicVolume) + "%" : "OFF";
    const std::string levels = "SOUND " + soundLevel + "    MUSIC " + musicLevel;
    draw_centered(*textRenderer, renderer, levels, 790, glm::vec4(0.8f, 0.8f, 0.8f, 1.0f));

    settingsItems[0].text = audio_manager.soundOn ? "SOUND: ON" : "SOUND: OFF";
    settingsItems[1].text = audio_manager.musicOn ? "MUSIC: ON" : "MUSIC: OFF";

    for (auto &b : settingsItems)
        draw_button(*textRenderer, renderer, b);
}
