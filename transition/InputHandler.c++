#include <transition/InputHandler.h>
#include <State.h>
#include <GLFW/glfw3.h>

int mouseX = 0, mouseY = 0;
bool mousePressed = false;
bool keyESCPressed = false;

bool mouseClicked = false;
bool jumpTapped = false;
bool duckTapped = false;

static void mouseButtonCallback(GLFWwindow*, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        mouseClicked = true;
    }
}

static void keyCallback(GLFWwindow *, int key, int, int action, int) {
    if (action != GLFW_PRESS)
        return;
    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
        jumpTapped = true;
    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
        duckTapped = true;
}

void init_input() {
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetKeyCallback(window, keyCallback);
}

void assign_input() {
    if (window == nullptr) return;

    double x = 0.0, y = 0.0;
    glfwGetCursorPos(window, &x, &y);
    mouseX = static_cast<int>(x);
    mouseY = static_cast<int>(y);

    mousePressed  = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    keyESCPressed = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
}

void handle_input() {
    if (window == nullptr) return;

    if (state == PLAY) {
        for (auto &p : players)
        {
            if (!lanes[p.lane].selected)
                continue;
            if (jumpTapped)
                p.jump();
            if (duckTapped)
                p.duck();
        }
    }
    if (state == PAUSE) {

    }
    if (state == WIN || state == LOSE) {

    }
    if (state == HOME) {
        
    }

    jumpTapped = false;
    duckTapped = false;

    if (mouseClicked) {
        mouseClicked = false;   // consume the click
        // click logic using mouseX, mouseY:
        //   no lane selected   -> choose the lane
        //   lane selected      -> choose a player card
        //   defense selected   -> choose a position in the lane
        //   no player selected -> next click unselects the lane
    }

    if (keyESCPressed) glfwSetWindowShouldClose(window, true);
}