enum class EnemyType {
  UpperRangedEnemy,
  LowerRangedEnemy,
  MeleeEnemy
};

class Enemy { 
  private:
    EnemyType type;
    int lane;
    double x;

    int health;
    int maxHealth;

  public:
    Enemy(EnemyType type, int lane);

    void move(float dt);
    void takeDamage(int amount);
    bool isAlive() const;
};