#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>
#include <state/Arrow.h>
#include <state/Coin.h>
#include <state/Lane.h>
#include <transition/WaveManager.h>
#include <transition/InputHandler.h>
#include <vector>

const enum GameState {
    PLAY,
    PAUSE,
    WIN,
    LOSE,
    HOME
};

struct State {
    int coin_count;

    std::vector<Player> players;
    std::vector<Enemy> enemies;
    std::vector<Coin> coins;
    std::vector<Arrow> arrows;
    std::vector<int> selected_lanes;

    GameStatw

    bool defense_selected;
    bool ranged_selected;
    bool melee_selected;

    WaveManager wave_manager;
};

