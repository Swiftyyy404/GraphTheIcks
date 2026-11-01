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
    int damage;

  public:
    int lane;
    double x;

    Enemy(EnemyType type, int lane);

    void move(float dt);
    void takeDamage(int dmg);
    bool isAlive() const;
    bool canMove() const;

    bool canAttack();
    void attack();
};