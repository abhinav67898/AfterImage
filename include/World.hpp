#pragma once

#include <array>
#include <raylib.h>

struct World {
    std::array<Texture2D, 3> backgrounds = {};
};

constexpr float WORLD_WIDTH = 2000.0f;
constexpr float WORLD_HEIGHT = 2000.0f;

void drawWorld(const World& world);
bool initializeWorld(World& world);
void unloadWorld(World& world);