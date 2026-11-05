#include <ui/MenuManager.h>
#include <State.h>
#include <CONSTANTS.h>
#include <transition/Transition.h>
#include <ui/TextRenderer.h>
#include <ui/RectangleRenderer.h>
#include <cstdlib>

namespace
{
    const float BUTTON_W = 360.0f;
    const float BUTTON_H = 70.0f;
    const float BUTTON_X = (SCREEN_WIDTH - BUTTON_W) / 2.0f;
    const float TEXT_CAP_HEIGHT = 22.0f; // roughly how tall capital letters are at 32px

    MenuButton make_button(const char *text, float y, std::function<void()> onClick)
    {
        return MenuButton{text, glm::vec2(BUTTON_X, y), glm::vec2(BUTTON_W, BUTTON_H), false, onClick};
    }

    void draw_centered_text(TextRenderer &text, RectangleRenderer &r, const std::string &s, float y, const glm::vec4 &color)
    {
        float x = (SCREEN_WIDTH - text.measureWidth(s.c_str())) / 2.0f;
        text.draw(r, s.c_str(), x, y, color);
    }

    void draw_button(TextRenderer &text, RectangleRenderer &r, const MenuButton &btn)
    {
        glm::vec4 border = btn.isHovered ? glm::vec4(1.0f) : glm::vec4(0.6f, 0.6f, 0.6f, 1.0f);
        glm::vec4 fill = btn.isHovered ? glm::vec4(0.25f, 0.45f, 0.80f, 1.0f) : glm::vec4(0.12f, 0.15f, 0.25f, 0.9f);

        // texture 0 = plain colored rectangle
        r.draw(btn.position.x - 3, btn.position.y - 3, btn.size.x + 6, btn.size.y + 6, 0, border);
        r.draw(btn.position.x, btn.position.y, btn.size.x, btn.size.y, 0, fill);

        float w = text.measureWidth(btn.text.c_str());
        float x = btn.position.x + (btn.size.x - w) / 2.0f;
        float y = btn.position.y + (btn.size.y - TEXT_CAP_HEIGHT) / 2.0f;
        text.draw(r, btn.text.c_str(), x, y, glm::vec4(1.0f));
    }
}

MenuManager::MenuManager(TextRenderer *tr) : textRenderer(tr)
{
    reset();
}

void MenuManager::reset()
{
    mainMenuItems.clear();
    mainMenuItems.push_back(make_button("START GAME", 450, []()
                                        {
                                            reset_game();
                                            state = CUTSCENE; // main menu -> cutscene -> (cutscene sets PLAY by itself)
                                        }));
    mainMenuItems.push_back(make_button("EXIT", 350, []()
                                        { exit(0); }));

    gameOverItems.clear();
    gameOverItems.push_back(make_button("PLAY AGAIN", 420, []()
                                        {
        reset_game();
        cutscene_time = CUTSCENE_HANDOFF; // skip the long cutscene, just do the fade + card slide
        state = PLAY; }));
    gameOverItems.push_back(make_button("MAIN MENU", 320, []()
                                        {
        reset_game();
        state = HOME; }));
}

void MenuManager::update(glm::vec2 mousePos)
{
    if (state == HOME)
    {
        for (auto &btn : mainMenuItems)
            btn.checkHover(mousePos);
    }
    else if (state == WIN || state == LOSE)
    {
        for (auto &btn : gameOverItems)
            btn.checkHover(mousePos);
    }
}

void MenuManager::handleClick()
{
    if (state == HOME)
    {
        for (auto &btn : mainMenuItems)
        {
            if (btn.isHovered)
            {
                btn.onClick();
                return;
            }
        }
    }
    else if (state == WIN || state == LOSE)
    {
        for (auto &btn : gameOverItems)
        {
            if (btn.isHovered)
            {
                btn.onClick();
                return;
            }
        }
    }
}

void MenuManager::drawMainMenu(RectangleRenderer &renderer)
{
    if (!textRenderer)
        return;

    renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0.0f, 0.0f, 0.0f, 0.35f)); // darken background
    draw_centered_text(*textRenderer, renderer, gameTitle, 700, glm::vec4(1.0f));

    for (const auto &btn : mainMenuItems)
        draw_button(*textRenderer, renderer, btn);
}

void MenuManager::drawGameOver(RectangleRenderer &renderer, bool won)
{
    if (!textRenderer)
        return;

    renderer.draw(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, 0, glm::vec4(0.0f, 0.0f, 0.0f, 0.6f)); // dark overlay over the game

    glm::vec4 titleColor = won ? glm::vec4(1.0f, 0.84f, 0.0f, 1.0f) : glm::vec4(1.0f, 0.2f, 0.2f, 1.0f);
    draw_centered_text(*textRenderer, renderer, won ? "VICTORY!" : "GAME OVER", 600, titleColor);

    for (const auto &btn : gameOverItems)
        draw_button(*textRenderer, renderer, btn);
}
