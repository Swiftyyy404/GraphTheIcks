#pragma once
enum class EnemyType {
  UpperRangedEnemy,
  LowerRangedEnemy,
  MeleeEnemy
};

enum class EnemyStatus {
  WALKING,
  ATTACKING,
  STANDING,
  DYING
};

class Enemy {
  private:
    EnemyType type;

    int health;
    int maxHealth;
    float attackCooldown = 0.0f;
    int damage;

    void setStatus(EnemyStatus newStatus);

  public:
    int lane;
    double x;
    EnemyStatus status = EnemyStatus::WALKING;
    float statusTime = 0.0f;

    Enemy(EnemyType type, int lane);

    void move(float dt);
    void takeDamage(int dmg);
    bool isAlive() const;
    bool canMove() const;
    int attackDamage() const;
    void updateAttackCooldown(float dt);
    void resetAttackCooldown();

    bool canAttack();
    void attack();
    void updateStatus(float dt);
    bool isDoneDying() const;
    float getHealthRatio() const;
    EnemyType getEnemyType() const;
};