#pragma once
#include <ui/RectangleRenderer.h>

#define HEALTH_BAR_WIDTH 40
#define HEALTH_BAR_HEIGHT 5
#define HEALTH_BAR_OFFSET 0

//x, top, width are the sprites x, top, width. lazem 3ashan el health bar yekon fo2eh
void drawHealthBar(RectangleRenderer& renderer, float x, float top, float width, float ratio);