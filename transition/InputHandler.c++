#include <transition/InputHandler.h>
#include <State.h>
#include <GLFW/glfw3.h>

int mouseX = 0, mouseY = 0;
bool mousePressed = false;
bool keyWPressed = false;
bool keySPressed = false;
bool keyESCPressed = false;

bool mouseClicked = false;

static void mouseButtonCallback(GLFWwindow*, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        mouseClicked = true;
    }
}

void init_input() {
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
}

void assign_input() {
    if (window == nullptr) return;

    double x = 0.0, y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    mouseX = static_cast<int>(x);
    mouseY = static_cast<int>(y);

    mousePressed  = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    keyWPressed   = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
    keySPressed   = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
    keyESCPressed = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
}

void handle_input() {
    if (window == nullptr) return;

    if (state == PLAY) {

    } 
    if (state == PAUSE) {

    } 
    if (state == WIN || state == LOSE) {

    }
    if (state == HOME) {
        
    }


    if (mouseClicked) {
        mouseClicked = false;   // consume the click
        // click logic using mouseX, mouseY:
        //   no lane selected   -> choose the lane
        //   lane selected      -> choose a player card
        //   defense selected   -> choose a position in the lane
        //   no player selected -> next click unselects the lane
    }

    if (keyWPressed) { /* jump */ }
    if (keyESCPressed) glfwSetWindowShouldClose(window, true);
}