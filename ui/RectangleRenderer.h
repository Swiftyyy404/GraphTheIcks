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
            const glm::vec4& tint = glm::vec4(1.0f));
};
// bottom left corner is (x, y).