#include <ui/render/HealthBar.h>
#include <CONSTANTS.h>

static glm::vec4 colorForRatio(float ratio){
    if(ratio > 0.5f){
        return glm::vec4(0.2f, 0.85f, 0.2f, 1.0f); //green
    }else if(ratio > 0.25f){
        return glm::vec4(0.95f, 0.8f, 0.1f, 1.0f); //yellow
    }else{
        return glm::vec4(0.9f, 0.15f, 0.15f, 1.0f); //red
    }
}

void drawHealthBar(RectangleRenderer& renderer, float x, float top, float width, float ratio){
    if(ratio <= 0.0f) return;

    const float _x = x + (width - HEALTH_BAR_WIDTH) / 2.0f;
    const float _y = top + HEALTH_BAR_OFFSET;

    renderer.draw(_x, _y, HEALTH_BAR_WIDTH, HEALTH_BAR_HEIGHT, 0, glm::vec4(0.1f, 0.1f, 0.1f, 0.7f)); //grey border
    renderer.draw(_x, _y, HEALTH_BAR_WIDTH * ratio, HEALTH_BAR_HEIGHT, 0, colorForRatio(ratio));
}