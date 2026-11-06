#include <State.h>

void init_state() {
    coin_count = STARTING_COINS;
    lanes.assign(NUM_LANES, Lane{});
    cards = {Card{MELEE_PLAYER_COST}, Card{RANGED_PLAYER_COST}, Card{DEFENSE_PLAYER_COST}};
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
        cards[i].setBuyable(i == 0);
    }

    current_time = 0.0f;
    cutscene_time = 0.0f;
    wave_manager.reset();
}
