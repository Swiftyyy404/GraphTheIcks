
enum class PlayerType {
  MeleePlayer,
  RangedPlayer,
  DefensePlayer
};
enum class PState { 
  Walk,
  Attack, 
  Jump, 
  Duck, 
  Idle
};

class Player { 
  private:
    PlayerType type;
    int lane;
    double x;

    int health;
    int maxHealth;

  public:
    Player(PlayerType type, int lane);

    void move(float dt);
    void takeDamage(int amount);
    bool isAlive() const;
    bool canMove() const;
};
