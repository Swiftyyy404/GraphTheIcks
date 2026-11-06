#define GLAD_GL_IMPLEMENTATION

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <CONSTANTS.h>
#include <State.h>
#include <transition/InputHandler.h>
#include <ui/Renderer.h>
#include <ui/MenuManager.h>
#include <transition/Transition.h>
#include <state/BackgroundMusic.h>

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

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    init_input();

    Renderer renderer;
    global_menu_manager = &renderer.get_menu_manager();
    double previous_time = glfwGetTime();

    init_state();
    BackgroundMusic backgroundMusic;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        double now = glfwGetTime();
        float dt = static_cast<float>(now - previous_time);
        previous_time = now;
        handle_transition(dt);
        const bool sceneEnded = state != HOME && state != SETTINGS && state != CUTSCENE
            && cutscene_time >= CUTSCENE_END;
        backgroundMusic.update(sceneEnded, audio_manager.musicOn, audio_manager.musicVolume);

        int framebufferWidth, framebufferHeight;
        glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
        glViewport(0, 0, framebufferWidth, framebufferHeight);
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        renderer.render();
        glfwSwapBuffers(window);
    }

    renderer.exterminate();
    glfwDestroyWindow(window);
    glfwTerminate();
    
    return 0;
}
