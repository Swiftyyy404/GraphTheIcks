#include <vector>
#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>
#include <state/Arrow.h>
#include <state/Coin.h>
#include <transition/WaveManager.h>
#include <transition/InputHandler.h>


struct State {
    int coin_count;

    std::vector<Player> players;
    std::vector<Enemy> enemies;
    std::vector<Coin> coins;
    std::vector<Arrow> arrows;
    std::vector<int> selected_lanes;

    WaveManager wave_manager;
    InputHandler input_handler;
};


// x x x 
// x x  x 


// last_wave <- 17.5s
// wait(4)



/*
    while (true) {
    }

*/