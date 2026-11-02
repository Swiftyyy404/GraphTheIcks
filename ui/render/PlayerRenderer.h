#pragma once
#include <ui/RectangleRenderer.h>
#include <ui/SpriteSheet.h>
#include <state/Entity/Player.h>

class PlayerRenderer {
    private:
        static const int NUM_STATUSES = 6; // no. values in PlayerStatus

        SpriteSheet fin[NUM_STATUSES];
        SpriteSheet flame_princess[NUM_STATUSES];
        SpriteSheet jake[NUM_STATUSES];

        SpriteSheet *sheets_for(PlayerType type);
    public:
        PlayerRenderer();

        void render_players(RectangleRenderer &rectangle_renderer);
        void exterminate();

        PlayerRenderer(const PlayerRenderer &) = delete;
        PlayerRenderer &operator=(const PlayerRenderer &) = delete;
};