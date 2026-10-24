#pragma once
enum class EnemyType {
  UpperRangedEnemy,
  LowerRangedEnemy,
  MeleeEnemy
};

class Enemy { 
  private:
    EnemyType type;

    int health;
    int maxHealth;

  public:
    int lane;
    double x;

    Enemy(EnemyType type, int lane);

    void move(float dt);
    void takeDamage(int amount);
    bool isAlive() const;
};