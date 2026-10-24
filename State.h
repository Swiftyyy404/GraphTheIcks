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

int coin_count;
float current_time = 0.0f;

std::vector<Player> players;
std::vector<Enemy> enemies;
std::vector<Coin> coins;
std::vector<Arrow> arrows;
std::vector<Lane> selected_lanes;

GameState state;

bool defense_selected;
bool ranged_selected;
bool melee_selected;

WaveManager wave_manager;

