#include <transition/WaveManager.h>
#include <State.h>
#include <CONSTANTS.h>
#include <algorithm>

//################################# ALL OF THESE CAN BE CHANGED BTW #####################################

// rows = enemies per each wave, columns = {UpperRangedEnemy, LowerRangedEnemy, MeleeEnemy}
const int ENEMIES_PER_WAVE[NUM_WAVES][3] = {
    {3, 0, 0},
    {3, 2, 0},
    {5, 4, 1}
};

// time each wave spawns enemies for
const float WAVE_DURATION[NUM_WAVES] = {25.0f, 20.0f, 20.0f};

// time between waves (2 seconds between cutscene and wave 1 just for a little breathing room)
const float WAVE_BREAK_DURATION[NUM_WAVES] = {2.0f, 5.0f, 5.0f};

//#######################################################################################################

void WaveManager::start_next_wave()
{
    wave++;

    int wave_size = 0;
    for(int i = 0; i < 3; i++){
        remaining_enemies[i] = ENEMIES_PER_WAVE[wave - 1][i];
        wave_size += ENEMIES_PER_WAVE[wave-1][i];
    }

    std::uniform_real_distribution<float> time_distribution(0.0f, WAVE_DURATION[wave - 1]); // create a distribution between 0 and wave_duration
    spawn_times.clear();
    for(int i = 0; i< wave_size; i++){
        spawn_times.push_back(time_distribution(rng));
    }

    std::sort(spawn_times.begin(), spawn_times.end());

    spawn_times[0] = 0.0f;
    next_spawn_index = 0;
    state = WaveState::Spawning;
}

void WaveManager::handle_placement(float current_time){

}

void WaveManager::place_enemy(EnemyType type, int lane){

}

EnemyType WaveManager::get_random_enemy_type()
{

}

void WaveManager::update(float current_time) {
    if(state == WaveState::Spawning){

    }
    else if(state == WaveState::WaitingForClear){

    }
    else if(state == WaveState::Break){

    }
}

void WaveManager::reset() {
    wave = 0;
    state = WaveState::WaitingForClear;
    spawn_times.clear();
    next_spawn_index = 0;
    wave_start_time = 0.0f;
    break_end_time = 0.0f;
}

bool WaveManager::all_waves_done() {
    return state == WaveState::Done;
}
bool WaveManager::is_in_break(){
    return state == WaveState::Break;
}
int WaveManager::get_current_wave(){
    return wave;
}

