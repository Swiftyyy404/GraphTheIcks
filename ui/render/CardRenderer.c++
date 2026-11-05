#include <glad/gl.h>

#include <ui/render/CardRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>

CardRenderer::CardRenderer() {
    try {
        finn_texture = load_texture("sprites/cards/FINN_CARD.png");
        flame_princess_texture = load_texture("sprites/cards/FLAME_PRINCESS_CARD.png");
        jake_texture = load_texture("sprites/cards/JAKE_CARD.png");
    } catch (...) {
        exterminate();
        throw;
    }
}


void CardRenderer::render_cards(RectangleRenderer& rectangle_renderer, float y_offset) { // y_offset so cards can slide vertically after the cutscene
    const unsigned int textures[] = {finn_texture, flame_princess_texture, jake_texture};
    const glm::vec4 normal_tint(1.0f);
    const glm::vec4 hover_tint(1.15f, 1.15f, 1.15f, 1.0f);
    const glm::vec4 dimmed_tint(0.6f, 0.6f, 0.6f, 1.0f);
    const glm::vec4 outline_color(1.0f, 0.85f, 0.4f, 1.0f);
    const float outline_width = 3.0f;

    for (int i = 0; i < 3; ++i) {
        const float x = CARD_X + i * (CARD_WIDTH + CARD_GAP);
        const bool buyable = i < cards.size() && cards[i].buyable;
        const bool hovered = buyable && cards[i].hovered;
        const bool selected = buyable && cards[i].selected;

        rectangle_renderer.draw(x, (CARD_Y + y_offset), CARD_WIDTH, CARD_HEIGHT, textures[i],
                                !buyable ? dimmed_tint : (hovered ? hover_tint : normal_tint));

        if (selected) {
            rectangle_renderer.draw(x, (CARD_Y + y_offset), CARD_WIDTH, outline_width, 0, outline_color);
            rectangle_renderer.draw(x, (CARD_Y + y_offset) + CARD_HEIGHT - outline_width, CARD_WIDTH, outline_width, 0, outline_color);
            rectangle_renderer.draw(x, (CARD_Y + y_offset), outline_width, CARD_HEIGHT, 0, outline_color);
            rectangle_renderer.draw(x + CARD_WIDTH - outline_width, (CARD_Y + y_offset), outline_width, CARD_HEIGHT, 0, outline_color);
        }
    }
}

void CardRenderer::exterminate() {
    glDeleteTextures(1, &finn_texture);
    glDeleteTextures(1, &flame_princess_texture);
    glDeleteTextures(1, &jake_texture);
}
