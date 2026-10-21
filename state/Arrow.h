
enum class ArrowType {
  PlayerArrow,
  EnemyArrow
};
enum class ArrowHeight {
  Upper,
  Middle,
  Lower
};


class Arrow {
  private:
    ArrowType type;
    ArrowHeight height;
    int lane;
    double x;

  public:
    Arrow(ArrowType type, ArrowHeight height, int lane, float x);

    void move(float dt);
    void takeDamage(int amount);
    bool isAlive() const;
};