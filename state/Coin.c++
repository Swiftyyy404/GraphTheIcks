#include <state/Coin.h>
#include <State.h>
#include <CONSTANTS.h>

#include <algorithm>


#define FRAME_INTERVAL 0.15

Coin::Coin(int _lane, float _x) {
    lane = _lane;
    x = _x;
}

bool Coin::canBeCollected() {
    return std::any_of(players.begin(), players.end(), [this](const Player& player) {
        return player.lane == lane
            && x + COIN_WIDTH >= player.x
            && x <= player.x + PLAYER_WIDTH;
    });
}

void Coin::collect() {
    const auto coin = std::find_if(coins.begin(), coins.end(), [this](const Coin& candidate) {
        return &candidate == this;
    });

    if (coin == coins.end()) return;

    coin_count += 10;
    if (audio_manager.soundOn) {
        audio_manager.play_sound("sounds/Coin Collection.wav");
    }
    coins.erase(coin);
}

void Coin::updateStatus(float dt) {
    statusTime += dt;
}
