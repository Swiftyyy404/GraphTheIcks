#define GLAD_GL_IMPLEMENTATION

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <CONSTANTS.h>
#include <State.h>
#include <transition/InputHandler.h>
#include <ui/Renderer.h>
#include <ui/MenuManager.h>
#include <transition/Transition.h>

GLFWwindow* window = nullptr;
// zawedt dah hena 3shan ywary el main menu
MenuManager* global_menu_manager = nullptr;

namespace {
bool characters_are_touching(const Player& player, const Enemy& enemy) {
    return player.lane == enemy.lane
        && player.x + CHARACTER_WIDTH >= enemy.x
        && enemy.x + CHARACTER_WIDTH >= player.x;
}
}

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
    cards = {Card{MELEE_PLAYER_COST}, Card{RANGED_PLAYER_COST}, Card{DEFENSE_PLAYER_COST}};
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    init_input();

    Renderer renderer;
    global_menu_manager = &renderer.get_menu_manager();
    double previous_time = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        current_time = glfwGetTime();
        float dt = static_cast<float>(current_time - previous_time);
        previous_time = current_time;
        handle_transition(dt);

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
