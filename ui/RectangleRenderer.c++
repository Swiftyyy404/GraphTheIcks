#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "RectangleRenderer.h"
#include <CONSTANTS.h>

const glm::mat4 projection = glm::ortho(
    0.0f, static_cast<float>(SCREEN_WIDTH),
    0.0f, static_cast<float>(SCREEN_HEIGHT),
    -1.0f, 1.0f
);

const char *VertexShader = R"(
    #version 330 core
    layout(location = 0) in vec2 aPos;

    uniform mat4 model;
    uniform mat4 projection;
    uniform vec4 uvRect;
    
    out vec2 texCoord;
    
    void main() {
        gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
        texCoord = uvRect.xy + aPos * uvRect.zw;
    }
)";

const char* FragShader = R"(
    #version 330 core

    in vec2 texCoord;
    out vec4 fragColor;

    uniform sampler2D image;
    uniform vec4 tint;
    uniform bool useTexture;

    void main() {
        if (useTexture) {
            fragColor = texture(image, texCoord) * tint;
        } else {
            fragColor = tint;
        }
    }
)";


RectangleRenderer::RectangleRenderer() {
    float vertices[] = {
        0.0f, 0.0f,
        1.0f, 0.0f,
        0.0f, 1.0f,

        1.0f, 0.0f,
        1.0f, 1.0f,
        0.0f, 1.0f
    };  

    glGenBuffers(1, &VBO);  
    glBindBuffer(GL_ARRAY_BUFFER, VBO);  
    glBufferData(GL_ARRAY_BUFFER, sizeof vertices, vertices, GL_STATIC_DRAW);

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glVertexAttribPointer(
        0,                  
        2,                 
        GL_FLOAT,          
        GL_FALSE,          
        2 * sizeof(float), 
        (void*)0           
    );

    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    unsigned int vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &VertexShader, nullptr);
    glCompileShader(vertex);

    unsigned int fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &FragShader, nullptr);
    glCompileShader(fragment);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertex);
    glAttachShader(shaderProgram, fragment);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
}


void RectangleRenderer::draw(
    float x, float y, float width, float height,
    unsigned int texture, const glm::vec4& tint, const glm::vec4& uv
) {
    glm::mat4 model(1.0f);
    model = glm::translate(model, glm::vec3(x, y, 0.0f));
    model = glm::scale(model, glm::vec3(width, height, 1.0f));

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1, GL_FALSE, glm::value_ptr(model)
    );

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "projection"),
        1, GL_FALSE, glm::value_ptr(projection)
    );

    glUniform4fv(
        glGetUniformLocation(shaderProgram, "uvRect"),
        1, glm::value_ptr(uv)
    );

    glUniform4fv(
        glGetUniformLocation(shaderProgram, "tint"),
        1, glm::value_ptr(tint)
    );

    glUniform1i(
        glGetUniformLocation(shaderProgram, "useTexture"),
        texture != 0
    );

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    glUniform1i(
        glGetUniformLocation(shaderProgram, "image"), 0
    );

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glBindVertexArray(0);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void RectangleRenderer::exterminate() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
}
