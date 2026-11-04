#pragma once
#include <vector>



#define SCREEN_WIDTH 1900
#define SCREEN_HEIGHT 1000

#define PLAYER_SPEED 25
#define ENEMY_SPEED -25
#define MELEE_ENEMY_SPEED -35

#define ARROW_SPEED 50

#define NUM_WAVES 3
#define NUM_LANES 4

#define LANE_WIDTH 1000
#define LANE_HEIGHT 100

#define LANES_X ((SCREEN_WIDTH - LANE_WIDTH) / 2.)
#define LANES_Y ((SCREEN_HEIGHT - NUM_LANES * LANE_HEIGHT) / 4.5)

#define CARD_WIDTH 170
#define CARD_HEIGHT 200
#define CARD_GAP 10
#define CARD_X 100
#define CARD_Y 750

#define PLAYER_WIDTH 50
#define PLAYER_HEIGHT 80
#define CHARACTER_WIDTH 50
#define COIN_WIDTH 30
#define ARROW_WIDTH 30
#define ARROW_DAMAGE 1
#define ATTACK_INTERVAL 0.5f
//meele double speed.

#define BASE_X LANES_X
#define ENEMY_BASE_X (LANES_X + LANE_WIDTH)

#define JUMP_DURATION 0.8f
#define DUCK_DURATION 0.3f
#define ATTACK_ANIM_DURATION 0.4f // make sure it is less than ATTACK_INTERVAL
#define DEATH_DURATION 0.6f
#define PLAYER_FOOT_OFFSET 10
#define ANIMATION_FPS 10.0f

#define LANE_Y(lane) ((float)(LANES_Y + (lane) * LANE_HEIGHT))

#define inf 1e6

const std::vector<int> _LANES_X = {355, 100, 100, 100};
const std::vector<int> _LANES_Y = {45, 300, 400, 500};

const std::vector<int> _LANE_WIDTH = {1175, 1000, 1000, 1000};
const std::vector<int> _LANE_HEIGHT = {150, 100, 100, 100};