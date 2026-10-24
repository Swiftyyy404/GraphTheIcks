#define GLAD_GL_IMPLEMENTATION

#include <GLFW/glfw3.h>
#include <State.h>

GLFWwindow* window;

int main() {
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    
    double prev = glfwGetTime();

    while (true) {
        double now = glfwGetTime();
        double dt = now - prev;
        prev = now;

        glfwPollEvents();

        //TODO: DO THESE LINES
        /*
        if(state == GameState::PLAY){
            current_time += dt;
            .....
        }
        */



        // render(S);
        // handle_transitions(dt);

        glfwSwapBuffers(window);
    }

    return 0;
}