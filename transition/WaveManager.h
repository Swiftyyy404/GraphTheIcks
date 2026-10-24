#pragma once
#include <state/Entity/Enemy.h>
#include <vector>
#include <random>

enum class WaveState {
    Spawning,           // still spawning enemies in the wave
    WaitingForClear,    // waiting for last enemy of the wave to be cleared
    Break,              // break between waves
    Done,               // all waves are complete
};

class WaveManager {
    int wave = 0;
    WaveState state = WaveState::WaitingForClear;

    float wave_start_time = 0.0f;
    std::vector<float> spawn_times;
    std::size_t next_spawn_index = 0;
    float break_end_time = 0.0f;

    int remaining_enemies[3] = {0,0,0};

    std::mt19937 rng{std::random_device{}()};   // random number generator

    void start_next_wave();
    void handle_placement(float current_time);
    void place_enemy(EnemyType type, int lane);
    EnemyType get_random_enemy_type();

    public:
    void update(float current_time);    // call it every frame
    void reset();                       // call it when the game is reset
    bool all_waves_done();
    bool is_in_break();
    int get_current_wave();
};