#include <ui/render/CoinRenderer.h>
#include <ui/Animation.h>
#include <CONSTANTS.h>
#include <State.h>

CoinRenderer::CoinRenderer() {
    coin.load("sprites/coin/coin.png", 6);
}
void CoinRenderer::render_coins(RectangleRenderer& rectangle_renderer) {
    for (const Coin& c : coins) {
        const int frame = looping_frame(c.statusTime, 1.0f / 0.15f, coin.frameCount);
        const float height = COIN_WIDTH / coin.frameAspect();
        rectangle_renderer.draw(c.x + COIN_X_OFFSET, LANE_Y(c.lane) + COIN_Y_OFFSET,
                                COIN_WIDTH, height, coin.texture,
                                glm::vec4(1.0f), coin.frameUV(frame));
    }
}

void CoinRenderer::exterminate() {
    coin.exterminate();
}
