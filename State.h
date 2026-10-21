#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>
#include <state/Arrow.h>
#include <state/Coin.h>
#include <state/Lane.h>
#include <transition/WaveManager.h>
#include <transition/InputHandler.h>
#include <vector>

enum class GAME_STATE {
    MAIN_MENU,
    GAME,
    PAUSE,
    WIN,
    LOSE
};

int coin_count;
bool pending_defence_player_placement;

std::vector<Player> players;
std::vector<Enemy> enemies;
std::vector<Coin> coins;
std::vector<Arrow> arrows;
std::vector<Lane> lanes;

WaveManager wave_manager;
InputHandler input_handler;

GAME_STATE game_state;