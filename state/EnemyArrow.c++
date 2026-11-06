#include <state\EnemyArrow.h>
#include <State.h>
#include <CONSTANTS.h>

namespace {
    bool intersects(float arrowX, float targetX) {
        return arrowX + ARROW_WIDTH >= targetX
            && arrowX <= targetX + CHARACTER_WIDTH;
    }
    bool dodges(ArrowType type, const Player &player){
        return (type == ArrowType::UpperArrow && player.status == PlayerStatus::DUCKING) 
            || (type == ArrowType::LowerArrow && player.status == PlayerStatus::JUMPING);
    }
}

EnemyArrow::EnemyArrow(ArrowType _type, int _lane, float _x)
    : type(_type), lane(_lane), x(_x) {}

void EnemyArrow::move(float dt) {
    if (exploding) {
        explosion_time += dt;
        return;
    }

    x -= dt * ARROW_SPEED;
}

bool EnemyArrow::is_out_of_bounds() const {
    if (exploding) return false;

    return x + ARROW_WIDTH < LANES_X;
}

Player *EnemyArrow::has_hit_player()
{
    if (exploding) return nullptr;

    bool touching_someone = false;
    for (Player &player : players) {
        bool touching = player.isAlive() && player.lane == lane && intersects(static_cast<float>(x), player.x);

        if (!touching)
            continue;
        touching_someone = true;

        if (!passing_through && dodges(type, player))
            passing_through = true;
        
        if (!passing_through)
            return &player;
    }

    if (!touching_someone)
        passing_through = false;
    return nullptr;
}

void EnemyArrow::hit_player() {
    if (exploding) return;

    if (Player* player = has_hit_player()) {
        player->takeDamage(ARROW_DAMAGE);

        if (audio_manager.soundOn) {
            audio_manager.play_sound("sounds/Glass Break.wav");
        }

        exploding = true;
        explosion_time = 0.0f;
    }
}

int EnemyArrow::get_lane() const {
    return lane;
}

float EnemyArrow::get_x() const {
    return x;
}

ArrowType EnemyArrow::get_arrow_type() const {
    return type;
}

bool EnemyArrow::is_exploding() const {
    return exploding;
}

bool EnemyArrow::is_done_exploding() const {
    return exploding && explosion_time >= ARROW_EXPLOSION_DURATION;
}

float EnemyArrow::get_explosion_time() const {
    return explosion_time;
}
