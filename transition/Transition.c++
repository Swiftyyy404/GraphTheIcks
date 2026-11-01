#include <State.h>
#include <transition/InputHandler.h>

void handle_transition(double dt) {
    assign_input();
    handle_input();

    wave_manager.update(current_time);

    for (std::size_t i = 0; i < coins.size();) {
        if (coins[i].canBeCollected()) {
            coins[i].collect();
        } else {
            ++i;
        }
    }

    for (auto& p : players) {
        if (p.canMove()) {
            p.move(dt);
        }
    }
    for (auto& e : enemies) {
        if (e.canMove()) {
            e.move(dt);
        }
    }

    for (auto& p : players) {
        if (p.canAttack()) {
            p.attack();
        }
    }
    for (auto& e : enemies) {
        if (e.canAttack()) {
            e.attack();
        }
    }

    for (auto& arrow : player_arrows) {
        Enemy* e = arrow.has_hit_enemy();
        if (e != nullptr) {
            arrow.hit_enemy();
        }
    }

    for (auto& arrow : enemy_arrows) {
        Player* p = arrow.has_hit_player();
        if (p != nullptr) {
            arrow.hit_player();
        }
    }

}
