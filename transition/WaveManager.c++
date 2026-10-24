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
    while (next_spawn_index < spawn_times.size() && wave_start_time + spawn_times[next_spawn_index] <= current_time) { //while bc what if 2 enemies spawn at the same time
        EnemyType et = get_random_enemy_type();
        int lane = std::uniform_int_distribution<int>(1, NUM_LANES)(rng); //TODO: check if lanes are 0 based or 1 based
        place_enemy(et, lane);
        next_spawn_index++;
    }
}

void WaveManager::place_enemy(EnemyType type, int lane){
    enemies.push_back(Enemy(type, lane));
}

EnemyType WaveManager::get_random_enemy_type(){
    int total = remaining_enemies[0] + remaining_enemies[1] + remaining_enemies[2];

    int r = std::uniform_int_distribution<int>(1, total)(rng); // btw we didnt handle the case where total is 0 bc it is handled in the first condition of loop in handle_placement(float current_time)

    int j=0;
    while(r>remaining_enemies[j]){
        r -= remaining_enemies[j];
        j++;
    }
    remaining_enemies[j]--;
    return static_cast<EnemyType>(j);   //cast depends on order in enum EnemyType, so just carful of that
}

void WaveManager::update(float current_time) {
    if(state == WaveState::Spawning){
        handle_placement(current_time);
        if(next_spawn_index >= spawn_times.size()){
            state = WaveState::WaitingForClear;
        }
    }
    else if(state == WaveState::WaitingForClear){
        if(enemies.empty()){
            if(wave >= NUM_WAVES){
                state = WaveState::Done;
            }
            else{
                state = WaveState::Break;
                break_end_time = current_time + WAVE_BREAK_DURATION[wave];
            }
        }
    }
    else if(state == WaveState::Break){
        if(current_time >= break_end_time){
            wave_start_time = current_time;
            start_next_wave();
        }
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

