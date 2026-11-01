#define GLAD_GL_IMPLEMENTATION

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <CONSTANTS.h>
#include <State.h>
#include <transition/InputHandler.h>
#include <ui/Renderer.h>
 
GLFWwindow* window = nullptr;

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    window = glfwCreateWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Meow", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    gladLoadGL(glfwGetProcAddress);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    lanes.resize(NUM_LANES);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    init_input();

    Renderer renderer;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        assign_input();
        handle_input();

        for (std::size_t i = 0; i < coins.size();) {
            if (coins[i].canBeCollected()) {
                coins[i].collect();
            } else {
                ++i;
            }
        }

        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        renderer.render();

        int framebufferWidth, framebufferHeight;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
        glViewport(0, 0, framebufferWidth, framebufferHeight);

        glfwSwapBuffers(window);
    }

    renderer.exterminate();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
