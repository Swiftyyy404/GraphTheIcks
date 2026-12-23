#include <transition/InputHandler.h>
#include <State.h>
#include <GLFW/glfw3.h>
#include <CONSTANTS.h>
#include <ui/MenuManager.h>

namespace {
    bool inside(int x, int y, float bottom_left_x, float bottom_left_y, float width, float height) {
        return
            x >= bottom_left_x
         && x < bottom_left_x + width
         && y >= bottom_left_y
         && y < bottom_left_y + height;
    }
};

int mouseX = 0, mouseY = 0;
bool mousePressed = false;
bool keyESCPressed = false;

bool mouseClicked = false;
bool jumpTapped = false;
bool duckTapped = false;
bool escTapped = false;

static void keyCallback(GLFWwindow *, int key, int, int action, int) {
    if (action != GLFW_PRESS)
        return;
    if (key == GLFW_KEY_W || key == GLFW_KEY_UP)
        jumpTapped = true;
    if (key == GLFW_KEY_S || key == GLFW_KEY_DOWN)
        duckTapped = true;
    if (key == GLFW_KEY_ESCAPE)
        escTapped = true;
}

static void mouseButtonCallback(GLFWwindow*, int button, int action, int) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        mouseClicked = true;
    }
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

static bool any_attacker_alive() {
    for(const auto& p : players)
        if (p.isAlive() && p.getPlayerType() != PlayerType::DefensePlayer)
            return true;
    return false;
}

void handle_input_play() {
    if (state != PLAY) return;

    if (escTapped) {
        escTapped = false;
        jumpTapped = false; // don't let a W/S pressed now fire after resume
        duckTapped = false;
        for (auto &lane : lanes)
            lane.unhover();
        for (auto &card : cards)
            card.unhover();
        state = PAUSE;
        return;
    }

    /* -------         Handle mouse clicking lane -----------  */
    for (int i = 0; i < lanes.size(); i++) {
        const bool hovered = inside(mouseX, mouseY,
                                    _LANES_X[i], _LANES_Y[i],
                                    _LANE_WIDTH[i], _LANE_HEIGHT[i]);
        if (hovered) lanes[i].hover();
        else lanes[i].unhover();

        if (hovered && mouseClicked) {
            bool playerPlaced = false;

            for (int j = 0; j < cards.size() && j < 3; j++) {
                if (cards[j].selected) {
                    cards[j].deselect();

                    PlayerType type = (j == 0 ? PlayerType::MeleePlayer :
                                      j == 1 ? PlayerType::RangedPlayer:
                                      PlayerType::DefensePlayer);
                    float x = (type == PlayerType::DefensePlayer ? mouseX : BASE_X);

                    if (type == PlayerType::DefensePlayer) {
                        bool hasAttacker = false;
                        for (const auto &p : players)
                            if (p.lane == i && p.isAlive() && p.getPlayerType() != PlayerType::DefensePlayer)
                                hasAttacker = true;

                        if (!hasAttacker) {
                            playerPlaced = true;
                            break;
                        }
                    }

                    players.push_back(Player{type, i, x});
                    coin_count -= cards[j].getCost();
                    playerPlaced = true;
                    break;
                }
            }

            if (playerPlaced) {
                for (auto& c : cards) {
                    c.setBuyable(true);
                }   
                // If we just placed a player, don't toggle lane selection
                continue;
            }

            const bool select = !lanes[i].selected;
            if (select) lanes[i].select();
            else lanes[i].deselect();
        }
    }



    /* -------         Handle mouse clicking cards -----------  */
    for (int i = 0; i < cards.size(); i++) {
        if (!cards[i].isBuyable()) continue;

        const bool hovered = inside(mouseX, mouseY,
                                    CARD_X + i * (CARD_WIDTH + CARD_GAP), CARD_Y,
                                    CARD_WIDTH, CARD_HEIGHT);
        if (hovered) cards[i].hover();
        else cards[i].unhover();

        if (hovered && mouseClicked) {
            const bool select = !cards[i].selected;
            for (auto& card : cards) card.deselect();
            if (select) cards[i].select();
            if (audio_manager.soundOn) {
                audio_manager.play_sound("sounds/Button Click.wav");
            }
        }
    }


    /* -------         Handle jumping and ducking  -----------  */
    if (jumpTapped) {
        for (int i = 0; i < lanes.size(); i++) {
            if (lanes[i].selected) {
                for (auto& p : players) {
                    if (p.lane == i) {
                        p.jump();
                    }
                }
            }
        }
        jumpTapped = false;
    } else if (duckTapped) {
        for (int i = 0; i < lanes.size(); i++) {
            if (lanes[i].selected) {
                for (auto& p : players) {
                    if (p.lane == i) {
                        p.duck();
                    }
                }
            }
        }
        duckTapped = false;
    }
 
}

void handle_input_pause() {
    if (escTapped) {
        escTapped = false;
        state = PLAY;
        return;
    }

    jumpTapped = false; // swallow movement keys while paused
    duckTapped = false;

    if (global_menu_manager) {
        global_menu_manager->update({(float)mouseX, (float)mouseY});
        if (mouseClicked) {
            global_menu_manager->handleClick();
            mouseClicked = false;
        }
    }
}

void handle_input_win() {
    if (global_menu_manager) {
        global_menu_manager->update({(float)mouseX, (float)mouseY});
        if (mouseClicked) {
            global_menu_manager->handleClick();
            mouseClicked = false;
        }
    }
}

void handle_input_lose() {
    if (global_menu_manager) {
        global_menu_manager->update({(float)mouseX, (float)mouseY});
        if (mouseClicked) {
            global_menu_manager->handleClick();
            mouseClicked = false;
        }
    }
}

void handle_input_home() {
    if (global_menu_manager) {
        global_menu_manager->update({(float)mouseX, (float)mouseY});
        if (mouseClicked) {
            global_menu_manager->handleClick();
            mouseClicked = false;
        }
    }
}

void handle_input_settings(){
    if (escTapped) { // back to main menu
        escTapped = false;
        state = settings_return_state;
        return;
    }

    if (global_menu_manager) {
        global_menu_manager->update({(float)mouseX, (float)mouseY});
        if (mouseClicked) {
            global_menu_manager->handleClick();
            mouseClicked = false;
        }
    }
}
