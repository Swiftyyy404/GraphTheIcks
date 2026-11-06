#pragma once
#include <state/Entity/Player.h>
#include <state/Entity/Enemy.h>
#include <state/PlayerArrow.h>
#include <state/EnemyArrow.h>
#include <state/Coin.h>
#include <state/Lane.h>
#include <state/Card.h>
#include <transition/WaveManager.h>
#include <state/AudioManager.h>
#include <vector>

enum GameState {
    PLAY,
    PAUSE,
    WIN,
    LOSE,
    HOME,
    SETTINGS,
    CUTSCENE
};

inline int coin_count;
inline float current_time = 0.0f;
inline float cutscene_time = 0.0f;

inline std::vector<Player> players;
inline std::vector<Enemy> enemies;

inline std::vector<Coin> coins;

inline std::vector<PlayerArrow> player_arrows;
inline std::vector<EnemyArrow> enemy_arrows;

inline std::vector<Lane> lanes;
inline std::vector<Card> cards;

inline GameState state = HOME;
inline AudioManager audio_manager;

inline bool defense_selected;
inline bool ranged_selected;
inline bool melee_selected;

inline WaveManager wave_manager;

inline GameState settings_return_state = HOME;

void init_state();