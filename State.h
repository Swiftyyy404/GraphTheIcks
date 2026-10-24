#pragma once
#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>
#include <state/Arrow.h>
#include <state/Coin.h>
#include <state/Lane.h>
#include <transition/WaveManager.h>
#include <vector>

enum GameState {
    PLAY,
    PAUSE,
    WIN,
    LOSE,
    HOME
};

inline int coin_count;
inline float current_time = 0.0f;

inline std::vector<Player> players;
inline std::vector<Enemy> enemies;
inline std::vector<Coin> coins;
inline std::vector<Arrow> arrows;
inline std::vector<Lane> selected_lanes;

inline GameState state;

inline bool defense_selected;
inline bool ranged_selected;
inline bool melee_selected;

inline WaveManager wave_manager;

