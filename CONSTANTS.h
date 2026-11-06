#pragma once
#include <vector>



#define SCREEN_WIDTH 1900
#define SCREEN_HEIGHT 1000

#define UNICORN_WIDTH 160.0f
#define UNICORN_TOP_OFFSET 140.0f
#define UNICORN_SPEED 140.0f
#define UNICORN_INTERVAL 20.0f // seconds between passes
#define UNICORN_FRAME_COUNT 10
#define UNICORN_ANIMATION_FPS 10.0f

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

#define MELEE_PLAYER_COST 10
#define STARTING_COINS 30
#define RANGED_PLAYER_COST 20
#define DEFENSE_PLAYER_COST 30

#define PLAYER_WIDTH 80
#define PLAYER_HEIGHT 210.0f
#define DEFENSE_PLAYER_HEIGHT 180.0f
#define ENEMY_HEIGHT 200.0f
#define LOWER_RANGED_ENEMY_HEIGHT 160.0f
#define MELEE_ENEMY_HEIGHT 150.0f

#define PLAYER_X_OFFSET -90.0f
#define PLAYER_FOOT_OFFSET -32.0f
#define DEFENSE_PLAYER_X_OFFSET -75.0f
#define DEFENSE_PLAYER_FOOT_OFFSET -26.0f
#define ENEMY_X_OFFSET -25.0f
#define ENEMY_FOOT_OFFSET -30.0f
#define MELEE_ENEMY_FOOT_OFFSET 0.0f


#define ICE_KING_ATTACK_HEIGHT_SCALE 0.92f
#define ICE_KING_ATTACK_X_OFFSET (ENEMY_HEIGHT * 0.055f)
#define ICE_KING_ATTACK_Y_OFFSET (ENEMY_HEIGHT * 0.015f)

#define PLAYER_ARROW_X_OFFSET 0.0f
#define ENEMY_ARROW_X_OFFSET 0.0f
#define PLAYER_ARROW_Y_OFFSET 55.0f
#define UPPER_ARROW_Y_OFFSET 65.0f
#define LOWER_ARROW_Y_OFFSET 25.0f
#define PROJECTILE_ANIMATION_FPS 10.0f

#define CHARACTER_WIDTH 50
#define COIN_WIDTH 30
// Coin drawing offsets from its X position and lane Y (independent of player padding).
#define COIN_X_OFFSET 0.0f
#define COIN_Y_OFFSET 10.0f
#define ARROW_WIDTH 40
#define ARROW_DAMAGE 1
#define ARROW_EXPLOSION_DURATION 0.5f
// Players and melee enemies use ATTACK_INTERVAL; ranged enemies use ENEMY_ATTACK_INTERVAL.
#define ATTACK_INTERVAL 1.5f
#define ENEMY_ATTACK_INTERVAL 3.0f
#define ENEMY_ATTACK_JITTER 0.2f

#define BASE_X LANES_X
#define LOSS_BOUNDARY_OFFSET 30.0f 
#define ENEMY_BASE_X (LANES_X + LANE_WIDTH)

#define BASE_MARGIN 20.0f
#define HOME_BASE_X (BASE_MARGIN - 60.0f)
#define BASE_CENTER_Y (SCREEN_HEIGHT / 3.0f)
#define HOME_BASE_WIDTH (BASE_X - BASE_MARGIN * 2.0f)
#define ENEMY_BASE_WIDTH (SCREEN_WIDTH - ENEMY_BASE_X - BASE_MARGIN)
// Preserve the base PNG aspect ratios and center both bases vertically.
#define HOME_BASE_HEIGHT (HOME_BASE_WIDTH * 1448.0f / 1086.0f)
#define ENEMY_BASE_HEIGHT (ENEMY_BASE_WIDTH * 1214.0f / 1295.0f)
#define HOME_BASE_Y (BASE_CENTER_Y - HOME_BASE_HEIGHT / 2.0f)
#define ENEMY_BASE_Y (BASE_CENTER_Y - ENEMY_BASE_HEIGHT / 2.0f)

// Eight 168x148 frames; anchor to the pole in the 1086x1448 home base PNG.
#define FLAG_FRAME_COUNT 8
#define FLAG_ANIMATION_FPS 10.0f
#define FLAG_WIDTH (HOME_BASE_WIDTH * 168.0f / 1086.0f)
#define FLAG_X (HOME_BASE_X + HOME_BASE_WIDTH * 570.0f / 1086.0f)
#define FLAG_Y (HOME_BASE_Y + HOME_BASE_HEIGHT * (1448.0f - 278.0f) / 1448.0f)

#define JUMP_DURATION 0.7f
#define DUCK_DURATION 0.7f
#define ATTACK_ANIM_DURATION 0.65f // less than ATTACK_INTERVAL - ENEMY_ATTACK_JITTER
#define PRINCESS_ATTACK_FRAMES 4
#define ICE_KING_ATTACK_FRAMES 4
#define PENGUIN_ATTACK_FRAMES 6
// Release as the final attack frame appears, before its end-of-animation hold.
#define PRINCESS_RELEASE_TIME (ATTACK_ANIM_DURATION * (PRINCESS_ATTACK_FRAMES - 1) / PRINCESS_ATTACK_FRAMES)
#define ICE_KING_RELEASE_TIME (ATTACK_ANIM_DURATION * (ICE_KING_ATTACK_FRAMES - 1) / ICE_KING_ATTACK_FRAMES)
#define PENGUIN_RELEASE_TIME (ATTACK_ANIM_DURATION * (PENGUIN_ATTACK_FRAMES - 1) / PENGUIN_ATTACK_FRAMES)
#define DEATH_DURATION 0.8f
#define ANIMATION_FPS 7.0f

#define inf 1e6

//COUNTERING EMPTY SPACE
#define HEAD_TOP 0.7f //head is at around 70-75% of height of sprite sheet
#define ENEMY_X_OFFSET -25.0f   // empty pixels to left
#define ICE_KING_X_OFFSET -90.0f // empty pixels to left
#define GUNTER_X_OFFSET -70.0f   // empty pixels to left

#define CUTSCENE_HANDOFF 17.0f // the white fade + the card slide starts at 17 secs
#define CUTSCENE_END 18.0f // game play starts at 18 sec

// Match the lane PNGs (including transparent padding) to the 1728x910 background.
// Keep fractional screen coordinates so both textures use the same pixel scale.
constexpr float LANE_SCALE_X = SCREEN_WIDTH / 1728.0f;
constexpr float LANE_SCALE_Y = SCREEN_HEIGHT / 910.0f;

// Fence follows the perspective along the treehouse side of the lanes.
constexpr float FENCE_X = 275.0f * LANE_SCALE_X;
constexpr float FENCE_Y = 40.0f * LANE_SCALE_Y;
constexpr float FENCE_HEIGHT = 400.0f * LANE_SCALE_Y;
constexpr float FENCE_WIDTH = FENCE_HEIGHT * 724.0f / 2171.0f;

const std::vector<float> _LANES_X = {
    337 * LANE_SCALE_X, 355 * LANE_SCALE_X, 368 * LANE_SCALE_X, 379 * LANE_SCALE_X
};
// Bottom-left Y = background height - PNG top - PNG height; bottom lane first.
const std::vector<float> _LANES_Y = {
    55 * LANE_SCALE_Y, 159 * LANE_SCALE_Y, 255 * LANE_SCALE_Y, 339 * LANE_SCALE_Y
};

const std::vector<float> _LANE_WIDTH = {
    1038 * LANE_SCALE_X, 1000 * LANE_SCALE_X, 962 * LANE_SCALE_X, 961 * LANE_SCALE_X
};
const std::vector<float> _LANE_HEIGHT = {
    97 * LANE_SCALE_Y, 89 * LANE_SCALE_Y, 83 * LANE_SCALE_Y, 83 * LANE_SCALE_Y
};


#define LANE_Y(lane) ((float)(_LANES_Y[lane]))
