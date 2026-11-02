#include <glad/gl.h>
#include <ui/SpriteSheet.h>
#include <ui/texture_loader.h>

void SpriteSheet::load(const char *path, int _frameCount) {
    texture = load_texture(path, &width, &height);
    frameCount = _frameCount;
}

bool SpriteSheet::isLoaded() const {
    return texture != 0;
}

float SpriteSheet::frameAspect() const {
    if (height == 0)
        return 1.0f;
    return (static_cast<float>(width) / frameCount) / height;
}

glm::vec4 SpriteSheet::frameUV(int frame) const {
    const float frameWidth = 1.0f / frameCount;
    return glm::vec4(frame * frameWidth, 0.0f, frameWidth, 1.0f);
}

void SpriteSheet::exterminate() {
    if (texture == 0)
        return;
    glDeleteTextures(1, &texture);
    texture = 0;
}
