// Standalone sprite preview: compile this instead of main.c++.
// Reuses only RectangleRenderer, SpriteSheet, and texture_loader.
#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <CONSTANTS.h>
#include <ui/Animation.h>
#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>

#include <algorithm>
#include <array>
#include <filesystem>
#include <iostream>
#include <string>

namespace {
struct Animation {
    const char* name;
    const char* file;
    int frames;
    float duration;
    SpriteSheet sheet;
};
}

int main() {
    if (!glfwInit()) {
        std::cerr << "Could not initialize GLFW.\n";
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    GLFWwindow* window = glfwCreateWindow(1000, 600, "Flame Princess sprite preview", nullptr, nullptr);
    if (!window) {
        std::cerr << "Could not create the preview window.\n";
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Could not load OpenGL.\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }
    glfwSwapInterval(1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // These counts match the current PNGs (ducking has three frames).
    std::array<Animation, 4> animations{{
        {"Walking", "FLAME_PRINCESS_WALKING.png", 8, 2.4f, {}},
        {"Jumping", "FLAME_PRINCESS_JUMPING.png", 8, 0.9f, {}},
        {"Ducking", "FLAME_PRINCESS_DUCKING.png", 3, 0.9f, {}},
        {"Dying", "FLAME_PRINCESS_DYING.png", 6, 1.5f, {}}
    }};
    RectangleRenderer renderer;
    int result = 0;
    try {
        // Absolute __FILE__ also lets the preview run outside the repo folder.
        auto folder = std::filesystem::path(__FILE__).parent_path()
                    / "sprites" / "flame_princess";
        for (auto& animation : animations) {
            const auto path = (folder / animation.file).string();
            animation.sheet.load(path.c_str(), animation.frames);
        }

        std::size_t current = 0;
        double started = glfwGetTime();
        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
                glfwSetWindowShouldClose(window, GLFW_TRUE);

            const double now = glfwGetTime();
            float elapsed = static_cast<float>(now - started);
            if (elapsed >= animations[current].duration) {
                current = (current + 1) % animations.size();
                started = now;
                elapsed = 0.0f;
            }
            const auto& animation = animations[current];
            const auto& sheet = animation.sheet;
            const std::string title = std::string("Flame Princess - ")
                + animation.name + " | Walking > Jumping > Ducking > Dying | Esc: close";
            glfwSetWindowTitle(window, title.c_str());

            int width, height;
            glfwGetFramebufferSize(window, &width, &height);
            // Preserve the renderer's coordinate system without stretching.
            const float scale = std::min(width / float(SCREEN_WIDTH),
                                         height / float(SCREEN_HEIGHT));
            const int viewportWidth = static_cast<int>(SCREEN_WIDTH * scale);
            const int viewportHeight = static_cast<int>(SCREEN_HEIGHT * scale);
            glViewport((width - viewportWidth) / 2, (height - viewportHeight) / 2,
                       viewportWidth, viewportHeight);
            glClearColor(0.12f, 0.14f, 0.19f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            const int frame = current == 0
                ? looping_frame(elapsed, 8.0f, sheet.frameCount)
                : oneshot_frame(elapsed, current == 3 ? 0.9f : animation.duration,
                                sheet.frameCount);
            // Center each frame in the same spot; no character movement.
            const float spriteHeight = 500.0f;
            const float spriteWidth = spriteHeight * sheet.frameAspect();
            renderer.draw((SCREEN_WIDTH - spriteWidth) / 2.0f,
                          (SCREEN_HEIGHT - spriteHeight) / 2.0f,
                          spriteWidth, spriteHeight, sheet.texture,
                          glm::vec4(1.0f), sheet.frameUV(frame));
            glfwSwapBuffers(window);
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        result = 1;
    }

    for (auto& animation : animations)
        animation.sheet.exterminate();
    renderer.exterminate();
    glfwDestroyWindow(window);
    glfwTerminate();
    return result;
}
