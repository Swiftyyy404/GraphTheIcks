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
        p.updateAttackCooldown(dt);
    }
    for (auto& e : enemies) {
        if (e.canMove()) {
            e.move(dt);
        }
        e.updateAttackCooldown(dt);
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

    for (std::size_t i = 0; i < enemy_arrows.size();) {
        enemy_arrows[i].move(dt);

        if (Player* player = enemy_arrows[i].has_hit_player()) {
            player->takeDamage(ARROW_DAMAGE);
            enemy_arrows.erase(enemy_arrows.begin() + i);
        }
        else if (enemy_arrows[i].is_out_of_bounds()) {
            enemy_arrows.erase(enemy_arrows.begin() + i);
        } else {
            ++i;
        }
    }

    for (std::size_t i = 0; i < player_arrows.size();) {
        player_arrows[i].move(dt);

        if (Enemy* enemy = player_arrows[i].has_hit_enemy()) {
            enemy->takeDamage(ARROW_DAMAGE);
            player_arrows.erase(player_arrows.begin() + i);
        }
        else if (player_arrows[i].is_out_of_bounds()) {
            player_arrows.erase(player_arrows.begin() + i);
        } else {
            ++i;
        }
    }
}
