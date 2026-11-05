#include <glad/gl.h>

#include <ui/render/CloudRenderer.h>
#include <ui/texture_loader.h>
#include <CONSTANTS.h>
#include <State.h>
#include <cmath>

CloudRenderer::CloudRenderer() {
    int width, height;
    cloud_texture = load_texture("sprites/background/CLOUD.png", &width, &height);
    cloud_aspect = static_cast<float>(width) / height;
}

void CloudRenderer::render_clouds(RectangleRenderer& rectangle_renderer) {
    struct Cloud {
        float width;
        float top_offset;
        float speed;
        float start_x;
    };

    const Cloud clouds[] = {
        {180.0f, 100.0f, 20.0f, SCREEN_WIDTH * 0.35f},
        {320.0f, 220.0f, 30.0f, SCREEN_WIDTH * 0.8f}
    };

    for (const Cloud& cloud : clouds) {
        const float height = cloud.width / cloud_aspect;
        // Wrap only after the whole cloud leaves the left edge.
        const float distance = SCREEN_WIDTH - cloud.start_x + current_time * cloud.speed;
        const float x = SCREEN_WIDTH - std::fmod(distance, SCREEN_WIDTH + cloud.width);
        const float y = SCREEN_HEIGHT - cloud.top_offset - height;

        rectangle_renderer.draw(x, y, cloud.width, height, cloud_texture);
    }
}

void CloudRenderer::exterminate() {
    glDeleteTextures(1, &cloud_texture);
}
