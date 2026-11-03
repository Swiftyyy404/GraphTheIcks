#pragma once
#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>
#include <state/Entity/Enemy.h>

class EnemyRenderer {
    private:
        static const int NUM_STATUSES = 4; // WALKING, ATTACKING, STANDING, DYING

        SpriteSheet upperRanged[NUM_STATUSES];
        SpriteSheet lowerRanged[NUM_STATUSES];
        SpriteSheet meleeEnemy[NUM_STATUSES];

        SpriteSheet *sheets_for(EnemyType type);
    public:
        EnemyRenderer();

        void render_enemies(RectangleRenderer &rectangle_renderer);
        void exterminate();

        EnemyRenderer(const EnemyRenderer &) = delete;
        EnemyRenderer &operator=(const EnemyRenderer &) = delete;
};
