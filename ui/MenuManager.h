#pragma once
#include <string>
#include <vector>
#include <functional>
#include <glm/glm.hpp>
#include <ui/TextRenderer.h>

// dah menu buttons data struct 3ady
struct MenuButton {
    std::string text;
    glm::vec2 position;
    glm::vec2 size;
    bool isHovered = false;
    std::function<void()> onClick;

    bool checkHover(glm::vec2 mouse) {
        isHovered = mouse.x >= position.x && mouse.x <= position.x + size.x
                 && mouse.y >= position.y && mouse.y <= position.y + size.y;
        return isHovered;
    }
};

class MenuManager {
    std::vector<MenuButton> mainMenuItems;
    std::vector<MenuButton> gameOverItems;
    std::vector<MenuButton> pauseItems;
    std::vector<MenuButton> settingsItems;
    int volume = 100;
    std::string gameTitle = "LANE TIME";
    TextRenderer* textRenderer;

    std::vector<MenuButton>* current_buttons();

public:
    MenuManager(TextRenderer* tr);
    void reset();
    void update(glm::vec2 mousePos);
    void handleClick();
    void drawMainMenu(RectangleRenderer& renderer);
    void drawGameOver(RectangleRenderer& renderer, bool won);
    void drawPause(RectangleRenderer& renderer);
    void drawSettings(RectangleRenderer &renderer);
    void set_text_renderer(TextRenderer* tr) { textRenderer = tr; }
};

inline MenuManager *global_menu_manager = nullptr;
