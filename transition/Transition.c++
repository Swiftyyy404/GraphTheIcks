#include <State.h>
#include <transition/InputHandler.h>
#include <transition/Transition.h>
#include <CONSTANTS.h>
#include <algorithm>

namespace {
    bool has_won() {
        return wave_manager.all_waves_done();
    }

    bool has_lost() {
        for (const auto& e : enemies) {
            if (e.x <= BASE_X - LOSS_BOUNDARY_OFFSET) {
                return true;
            }
        }
        return false;
    }
};

void handle_play(float dt) {
    if (has_won()) {
        state = WIN;
        return;
    } 
    if (has_lost()) {
        state = LOSE;
        return;
    }
    if(cutscene_time >= CUTSCENE_END)
        current_time +=dt;

    wave_manager.update(current_time);

    for (std::size_t i = 0; i < coins.size();) {
        if (coins[i].canBeCollected()) {
            coins[i].collect();
        } else {
            coins[i].updateStatus(dt);
            ++i;
        }
    }

    for (auto& p : players) {
        if (p.canMove()) {
            p.move(dt);
        }
        p.updateAttackCooldown(dt);
        p.updateStatus(dt);
    }
    for (auto& e : enemies) {
        if (e.canMove()) {
            e.move(dt);
        }
        e.updateAttackCooldown(dt);
        e.updateStatus(dt);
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
        if (!enemy_arrows[i].is_exploding() && enemy_arrows[i].has_hit_player()) {
            enemy_arrows[i].hit_player();
            ++i;
        }
        else if (enemy_arrows[i].is_done_exploding()) {
            enemy_arrows.erase(enemy_arrows.begin() + i);
        }
        else if (enemy_arrows[i].is_out_of_bounds()) {
            enemy_arrows.erase(enemy_arrows.begin() + i);
        } else {
            ++i;
        }
    }

    for (std::size_t i = 0; i < player_arrows.size();) {
        if (!player_arrows[i].is_exploding() && player_arrows[i].has_hit_enemy()) {
            player_arrows[i].hit_enemy();
            ++i;
        }
        else if (player_arrows[i].is_done_exploding()) {
            player_arrows.erase(player_arrows.begin() + i);
        }
        else if (player_arrows[i].is_out_of_bounds()) {
            player_arrows.erase(player_arrows.begin() + i);
        } else {
            ++i;
        }
    }

    for (auto& arrow : player_arrows) {
        arrow.move(dt);
    }
    for (auto& arrow : enemy_arrows) {
        arrow.move(dt);
    }

    for (std::size_t i = 0; i < players.size();) {
        if (players[i].isDoneDying())
            players.erase(players.begin() + i);
        else
            ++i;
    }

    for (std::size_t i = 0; i < enemies.size();) {
        if (enemies[i].isDoneDying()) {
            coins.push_back(Coin{enemies[i].lane, enemies[i].x});
            enemies.erase(enemies.begin() + i);
        }
        else {
            i++;
        }
    }
}

void handle_cutscene(float dt) {
    cutscene_time += std::min(dt, 0.1f); // min bc when dt is too big, a noticible part of cut scene is skipped (this wont affect physics of game bc cut scene is a actionless animation)
    if (cutscene_time >= CUTSCENE_HANDOFF) {
        state = PLAY;
    }
}

void handle_transition(float dt) {
    assign_input();

    if (state == CUTSCENE) {
        handle_cutscene(dt);
        mouseClicked = false;
        return;
    }

    if (cutscene_time < CUTSCENE_END)
        cutscene_time += std::min(dt, 0.1f); // for the white fade + card sliding (seconds 17-18)

    if (state == PLAY) {
        handle_play(dt);
        handle_input_play();
    }
    if (state == PAUSE) {
        handle_input_pause();
    }
    if (state == WIN) {
        handle_input_win();
    }
    if (state == LOSE) {    
        handle_input_lose();
    }
    if (state == HOME) {
        handle_input_home();
    }

    mouseClicked = false;
    escTapped = false;
}

void reset_game(){
    coin_count = STARTING_COINS;
    players.clear();
    enemies.clear();
    coins.clear();
    player_arrows.clear();
    enemy_arrows.clear();

    for(auto& lane: lanes) { 
        lane.deselect(); lane.unhover(); 
    }

    for (int i = 0; i < cards.size(); i++) {
        cards[i].deselect();
        cards[i].unhover();
        cards[i].updateBuyable(coin_count, i != 2);
    }

    current_time = 0.0f;
    cutscene_time = 0.0f;
    wave_manager.reset();
}
