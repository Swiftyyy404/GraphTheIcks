#include <state\EnemyArrow.h>
#include <State.h>
#include <CONSTANTS.h>

namespace {
bool intersects(float arrowX, float targetX) {
    return arrowX + ARROW_WIDTH >= targetX
        && arrowX <= targetX + CHARACTER_WIDTH;
}
bool dodges(ArrowType type, const Player &player){
    return (type == ArrowType::UpperArrow && player.status == PlayerStatus::DUCKING) || (type == ArrowType::LowerArrow && player.status == PlayerStatus::JUMPING);
}
}

EnemyArrow::EnemyArrow(ArrowType _type, int _lane, float _x)
    : type(_type), lane(_lane), x(_x) {}

void EnemyArrow::move(float dt) {
    x -= dt * ARROW_SPEED;
}

bool EnemyArrow::is_out_of_bounds() const {
    return x + ARROW_WIDTH < LANES_X;
}

Player* EnemyArrow::has_hit_player() {
    for (Player& player : players) {
        if (player.isAlive()
            && player.lane == lane
            && intersects(static_cast<float>(x), player.x)
            && !(type == ArrowType::UpperArrow && player.status == PlayerStatus::DUCKING)
            && !(type == ArrowType::LowerArrow && player.status == PlayerStatus::JUMPING)) {
            return &player;
        }
    }

    return nullptr;
}

Player *EnemyArrow::has_hit_player()
{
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
    if (Player* player = has_hit_player()) {
        player->takeDamage(ARROW_DAMAGE);
    }
}
