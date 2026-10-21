// spawning enemies
// selecting random lanes
// wave 1, 2, and 3 composition
// starting the next wave after the screen is clear
// checking whether all waves are complete

#include <Entity/Enemy.h>

class WaveManager {
    int wave;

    void start_next_wave() {
        // wave++
        // get number of enemies in the next wave
        // get a random array of size wave_size of random numbers uniformly selectedd from [0, 7]

        // sort the array
    }

    void handle_placement(float current_time) {
        // check if the next enemy should be placed at the current_time or not
        
        // if we should place an enemy
            // choose a random enemy type from the valid enemy types
            // choose a random lane
            // place an enemy
        
    }

    void place_enemy(EnemyType type, int lane) {
        // 
    }

};

/*
    [t1, t2, t3, t4, t5, t6]

*/