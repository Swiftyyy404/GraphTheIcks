enum class EnemyType {
    UpperEnemy,
    LowerEnemy,
    MeleeEnemy
};

class Player { 
  private:
    EnemyType type;
    int lane;
    double x;

    int health;
    int maxHealth;

  public:
    Player(EnemyType type, int lane);

    void move(/* we will decide on the parameters later */);
    void takeDamage(int amount);
    bool isAlive() const;
};