#pragma once
#include <glm/glm.hpp>             

class RectangleRenderer {
private:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int shaderProgram = 0;

public:
    RectangleRenderer();
    void exterminate();

    RectangleRenderer(const RectangleRenderer&) = delete;
    RectangleRenderer& operator=(const RectangleRenderer&) = delete;

    void draw(float x, float y, float width, float height,
            unsigned int texture,
            const glm::vec4& tint = glm::vec4(1.0f),
            const glm::vec4& uv = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f)); // uv = (x offset, y offset, x scale, y scale)
};
// bottom left corner is (x, y).

/*
 uv is needed to draw 1 frame that is in the sprite sheet bc a sprite sheet has many frames (clipping shewya ig)
 just leave it as is law enta 3aez te render the whole picture.
*/