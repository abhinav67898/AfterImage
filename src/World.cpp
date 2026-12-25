#include "World.hpp"

#include <raylib.h>

void drawWorld() {
    const Rectangle worldBoundary = {0, 0, WORLD_WIDTH, WORLD_HEIGHT};
    DrawRectangleRec(worldBoundary, WHITE);
    DrawRectangleLinesEx(worldBoundary, 10.0f, RED);
}