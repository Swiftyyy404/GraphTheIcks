#include <ui/MenuManager.h>
#include <State.h>
#include <ui/TextRenderer.h>
#include <ui/RectangleRenderer.h>
#include <iostream>

//simple helper l text centering (conceptually)
glm::vec2 center_text(const std::string& text, float screenWidth, float screenHeight, float offsetY = 0) {
    //lama n settle 3la actual game name, hn use textRenderer->getTextWidth(text)
    //bs for now we're using a reasonable estimate 3shan n center "GameTitleTBD"
    return glm::vec2(screenWidth * 0.35f, screenHeight * 0.8f + offsetY);
}

MenuManager::MenuManager(TextRenderer* tr) : textRenderer(tr) {
    reset();
}

void MenuManager::reset() {
    mainMenuItems.clear();

    //3shan n start game (button)
    mainMenuItems.push_back({
        "START GAME",
        glm::vec2(400, 350),
        glm::vec2(200, 50),
        false,
        []() { state = PLAY; }
    });

    //dah exit button
    mainMenuItems.push_back({
        "EXIT",
        glm::vec2(400, 280),
        glm::vec2(200, 50),
        false,
        []() { exit(0); }
    });

    gameOverItems.clear();
    gameOverItems.push_back({
        "TRY AGAIN",
        glm::vec2(400, 350),
        glm::vec2(200, 50),
        false,
        []() { state = HOME; }
    });
}

void MenuManager::update(glm::vec2 mousePos) {
    //updating el hover states
    if (state == HOME) {
        for (auto& btn : mainMenuItems) btn.checkHover(mousePos);
    } else if (state == WIN || state == LOSE) {
        for (auto& btn : gameOverItems) btn.checkHover(mousePos);
    }
}

void MenuManager::handleClick() {
    if (state == HOME) {
        for (auto& btn : mainMenuItems) {
            if (btn.isHovered) btn.onClick();
        }
    } else if (state == WIN || state == LOSE) {
        for (auto& btn : gameOverItems) {
            if (btn.isHovered) btn.onClick();
        }
    }
}

void MenuManager::drawMainMenu(RectangleRenderer& renderer) {
    if (!textRenderer) return;

    //drawing el title
    const auto titlePosition = center_text(gameTitle, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    textRenderer->draw(renderer, gameTitle.c_str(), titlePosition.x, titlePosition.y, glm::vec4(1.0f));

    //drawing el buttons
    for (const auto& btn : mainMenuItems) {
        glm::vec4 color = btn.isHovered ? glm::vec4(0.8f, 0.8f, 0.8f, 1.0f) : glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
        textRenderer->draw(renderer, btn.text.c_str(), btn.position.x, btn.position.y, color);
    }
}

void MenuManager::drawGameOver(RectangleRenderer& renderer, bool won) {
    if (!textRenderer){
        return;
    }
    glm::vec4 titleColor = won ? glm::vec4(1.0f, 0.84f, 0.0f, 1.0f) : glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
    std::string resultText = won ? "VICTORY!" : "GAME OVER";

    const auto titlePosition = center_text(resultText, SCREEN_WIDTH, SCREEN_HEIGHT, -50);
    textRenderer->draw(renderer, resultText.c_str(), titlePosition.x, titlePosition.y, titleColor);
    for (const auto& btn : gameOverItems) {
        glm::vec4 color = btn.isHovered ? glm::vec4(0.8f, 0.8f, 0.8f, 1.0f) : glm::vec4(0.5f, 0.5f, 0.5f, 1.0f);
        textRenderer->draw(renderer, btn.text.c_str(), btn.position.x, btn.position.y, color);
    }
}
