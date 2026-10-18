#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <chrono>
#include <iostream>
#include <thread>

constexpr double TICK = 0.250; // 250 ms = target of 4 FPS
constexpr double SPEED = 0.1;  // 5% of the [-1, +1] width per second

GLFWwindow* window = nullptr;

GLuint shaderProgram = 0;
GLuint VAO = 0;
GLuint VBO = 0;
GLint transformLocation = -1;

struct State {
    float x = -0.9f;
    float y = 0.0f;

    void add(double dt) {
        x += static_cast<float>(SPEED * dt);

        // Return to the left after leaving the screen.
        if (x > 1.1f) {
            x = -1.1f;
        }
    }
};

const char* vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPos;

uniform mat4 u_Transform;

void main() {
    gl_Position = u_Transform * vec4(aPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

void main() {
    FragColor = vec4(1.0, 0.5, 0.0, 1.0);
}
)";

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[1024];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);

        std::cerr << "Shader compilation failed:\n" << log << '\n';

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

bool initializeShaders() {
    GLuint vertexShader =
        compileShader(GL_VERTEX_SHADER, vertexShaderSource);

    if (!vertexShader) {
        return false;
    }

    GLuint fragmentShader =
        compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    if (!fragmentShader) {
        glDeleteShader(vertexShader);
        return false;
    }

    shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLint success = 0;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success) {
        char log[1024];
        glGetProgramInfoLog(
            shaderProgram, sizeof(log), nullptr, log
        );

        std::cerr << "Shader linking failed:\n" << log << '\n';

        glDeleteProgram(shaderProgram);
        shaderProgram = 0;
        return false;
    }

    transformLocation =
        glGetUniformLocation(shaderProgram, "u_Transform");

    return true;
}

void initializeSquare() {
    // Two triangles forming a square centered at (0, 0).
    float vertices[] = {
        -0.1f, -0.1f, 0.0f,
         0.1f, -0.1f, 0.0f,
         0.1f,  0.1f, 0.0f,

        -0.1f, -0.1f, 0.0f,
         0.1f,  0.1f, 0.0f,
        -0.1f,  0.1f, 0.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(vertices),
        vertices,
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        3 * sizeof(float),
        nullptr
    );

    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}

void render(const State& s) {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glm::mat4 transform = glm::translate(
        glm::mat4(1.0f),
        glm::vec3(s.x, s.y, 0.0f)
    );

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        transformLocation,
        1,
        GL_FALSE,
        glm::value_ptr(transform)
    );

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    glfwSwapBuffers(window);
}

int main() {
    // 1. Initialize GLFW and create a window.
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Keep the window square for this simple coordinate setup.
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    window = glfwCreateWindow(
        800, 800, "Moving Square", nullptr, nullptr
    );

    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);

    // 2. Load OpenGL functions with GLAD 2.
    if (!gladLoadGL(
        reinterpret_cast<GLADloadfunc>(glfwGetProcAddress)
    )) {
        std::cerr << "Failed to initialize GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    // Manual frame cap instead of VSync.
    glfwSwapInterval(0);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    // 3. Create graphics resources once.
    if (!initializeShaders()) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    initializeSquare();

    // 4. Initialize the state and timing.
    State s;
    double cur = glfwGetTime();

    using Clock = std::chrono::steady_clock;
    const auto frameDuration = std::chrono::duration<double>(TICK);

    // 5. Input → update → render → wait.
    while (!glfwWindowShouldClose(window)) {
        auto frameStart = Clock::now();

        double nxt = glfwGetTime();
        double dt = nxt - cur;
        cur = nxt;

        glfwPollEvents();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
            glfwSetWindowShouldClose(window, true);
        }

        if (glfwWindowShouldClose(window)) {
            break;
        }

        s.add(dt);
        render(s);

        // Returns immediately if the deadline has already passed.
        std::this_thread::sleep_until(frameStart + frameDuration);
    }

    // 6. Release graphics resources.
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}