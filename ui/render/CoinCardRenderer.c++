#include <glad/gl.h>

#include <ui/render/CoinCardRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>
#include <algorithm>
#include <string>

CoinCardRenderer::CoinCardRenderer() {
    coin_texture = load_texture("sprites/coin/coin_still.png");
}

void CoinCardRenderer::render_coin_card(RectangleRenderer& rectangle_renderer, TextRenderer& text_renderer) {
    const std::string count = std::to_string(coin_count);
    const float margin = 30.0f;
    const float padding = 12.0f;
    const float icon_size = 40.0f;
    const float gap = 12.0f;
    const float height = icon_size + padding * 2.0f;
    const float text_width = text_renderer.measureWidth(count.c_str());
    const float width = std::max(140.0f, padding * 2.0f + icon_size + gap + text_width);
    const float x = SCREEN_WIDTH - margin - width;
    const float y = SCREEN_HEIGHT - margin - height;

    rectangle_renderer.draw(x, y, width, height, 0, glm::vec4(0.1f, 0.1f, 0.15f, 0.85f));
    rectangle_renderer.draw(x + padding, y + padding, icon_size, icon_size, coin_texture);
    text_renderer.draw(rectangle_renderer, count.c_str(),
                       x + width - padding - text_width, y + height / 2.0f - 10.0f,
                       glm::vec4(1.0f, 0.85f, 0.4f, 1.0f));
}

void CoinCardRenderer::exterminate() {
    glDeleteTextures(1, &coin_texture);
}
