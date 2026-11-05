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

    bool checkHover(glm::vec2 mousePos) {
        isHovered = (mousePos.x >= position.x && mousePos.x <= position.x + size.x &&
                     mousePos.y >= position.y && mousePos.y <= position.y + size.y);
        return isHovered;
    }
};

class MenuManager {
    private:
        std::vector<MenuButton> mainMenuItems;
        std::vector<MenuButton> gameOverItems;
        std::string gameTitle = "GameTitleTBD"; //let's settle on a game name guys!!!
        TextRenderer* textRenderer;

    public:
        MenuManager(TextRenderer* tr);
        void update(glm::vec2 mousePos);
        void handleClick();
        void drawMainMenu(RectangleRenderer& renderer);
        void drawGameOver(RectangleRenderer& renderer, bool won);
        void reset();
        void set_text_renderer(TextRenderer* tr) { textRenderer = tr; }
};
