#include <CONSTANTS.h>
#include <algorithm>
#include <State.h>

enum class PlayerType {
  MeleePlayer,
  RangedPlayer,
  DefensePlayer
};
class Player { 
  private:
    PlayerType type;
    int lane;
    float x;

    int health;
    int maxHealth;

  public:
    Player(PlayerType _type, int _lane, float _x = BASE_X) {
        type = _type;
        lane = _lane;
        x = _x;

        health = maxHealth = (type == PlayerType::DefensePlayer ? 7 : 5);
    }

    void move(float dt) {
        if (!canMove()) return;

        double pos = inf;

        for (const auto& e : enemies) {
            if (e.lane == lane) {
                pos = std::min(pos, e.x);
            }
        }


    } 

    void takeDamage(int dmg) {
        health = std::max(health - dmg, 0);
    }

    bool isAlive() {
        return health >= 0;
    }

    bool canMove() {
        if (type == PlayerType::DefensePlayer) {
            return false;
        }

        /*
            TODO, check if the player's hitbox intersects with an enemy's hitbox
            if yes, return false
        */

        return true;
    }
};
