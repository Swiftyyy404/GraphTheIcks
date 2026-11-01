#define GLAD_GL_IMPLEMENTATION

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <CONSTANTS.h>
#include <State.h>
#include <transition/InputHandler.h>
#include <ui/Renderer.h>
 
GLFWwindow* window = nullptr;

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
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    init_input();

    Renderer renderer;
    float previousTime = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        assign_input();
        handle_input();

        const float currentFrameTime = static_cast<float>(glfwGetTime());
        const float deltaTime = currentFrameTime - previousTime;
        previousTime = currentFrameTime;

        for (Player& player : players) {
            player.updateAttackCooldown(deltaTime);
        }
        for (Enemy& enemy : enemies) {
            enemy.updateAttackCooldown(deltaTime);
        }

        for (std::size_t i = 0; i < arrows.size();) {
            arrows[i].move(deltaTime);

            if (Player* player = arrows[i].has_hit_player()) {
                player->takeDamage(ARROW_DAMAGE);
                arrows.erase(arrows.begin() + i);
            } else if (Enemy* enemy = arrows[i].has_hit_enemy()) {
                enemy->takeDamage(ARROW_DAMAGE);
                arrows.erase(arrows.begin() + i);
            } else if (arrows[i].is_out_of_bounds()) {
                arrows.erase(arrows.begin() + i);
            } else {
                ++i;
            }
        }

        for (Player& player : players) {
            if (!player.isAlive()) continue;

            for (Enemy& enemy : enemies) {
                if (enemy.isAlive() && characters_are_touching(player, enemy)) {
                    if (player.canAttack()) {
                        enemy.takeDamage(player.attackDamage());
                        player.resetAttackCooldown();
                    }
                    if (enemy.canAttack()) {
                        player.takeDamage(enemy.attackDamage());
                        enemy.resetAttackCooldown();
                    }
                    break;
                }
            }
        }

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
