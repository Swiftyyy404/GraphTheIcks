#pragma once
#include <glm/glm.hpp>

class SpriteSheet{
public:
    unsigned int texture = 0;
    int frameCount = 1;
    int width = 0;
    int height = 0;

    void load(const char *path, int frameCount);
    bool isLoaded() const;
    float frameAspect() const;          // (width / height) of one frame
    glm::vec4 frameUV(int frame) const; // to be passed as the uv param of RectangleRenderer::draw
    void exterminate();
};
