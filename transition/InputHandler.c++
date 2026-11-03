#include <transition/InputHandler.h>
#include <State.h>
#include <GLFW/glfw3.h>
#include <CONSTANTS.h>

namespace {
    bool inside(int x, int y, int bottom_left_x, int bottom_left_y, int width, int height) {
        return  
            x >= bottom_left_x 
         && x <= bottom_left_x + width 
         && y >= bottom_left_y 
         && y <= bottom_left_y + height; 
    }
};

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
    int width = 0, height = 0;
    glfwGetWindowSize(window, &width, &height);
    if (width > 0 && height > 0) {
        mouseX = static_cast<int>(x * SCREEN_WIDTH / width);
        mouseY = static_cast<int>((height - y) * SCREEN_HEIGHT / height);
    }

    mousePressed  = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    keyESCPressed = glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS;
}




void handle_input_play() {
    
    /* -------         Handle mouse clicking cards -----------  */
    for (std::size_t i = 0; i < cards.size() && i < 3; ++i) {
        const bool hovered = inside(mouseX, mouseY,
                                    CARD_X + i * (CARD_WIDTH + CARD_GAP), CARD_Y,
                                    CARD_WIDTH, CARD_HEIGHT);
        if (hovered) cards[i].hover();
        else cards[i].unhover();

        if (hovered && mouseClicked) {
            const bool select = !cards[i].selected;
            for (auto& card : cards) card.deselect();
            if (select) cards[i].select();
        }
    }

}

void handle_input_pause() {

}

void handle_input_win() {

}

void handle_input_lose() {

}

void handle_input_home() {

}
