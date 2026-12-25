#include "World.hpp"

#include <raylib.h>
#include <array>
#include <cmath>
#include <algorithm>

void drawWorld(const World& world) {
    float textureHeight = world.backgrounds[0].height;
    float textureWidth = world.backgrounds[0].width;
    std::size_t rows = std::ceil(WORLD_HEIGHT/textureHeight);
    std::size_t columns = std::ceil(WORLD_WIDTH/textureWidth);
    
    for(std::size_t row = 0; row < rows; row ++) {
        for(std::size_t column = 0; column < columns; column++) {
            const float x = column * textureWidth;
            const float y = row * textureHeight;
            float visibleWidth = std::min(textureWidth, WORLD_WIDTH - x);
            float visibleHeight = std::min(textureHeight, WORLD_HEIGHT - y);
            std::size_t textureIndex = (row + column) % world.backgrounds.size();
            const Rectangle rec = {0, 0, visibleWidth, visibleHeight};
            DrawTextureRec(world.backgrounds[textureIndex], rec, {x, y}, WHITE);
        }
    }
    const Rectangle worldBoundary = {0, 0, WORLD_WIDTH, WORLD_HEIGHT};
    DrawRectangleLinesEx(worldBoundary, 10.0f, RED);
}

bool initializeWorld(World& world) {
    for(int i = 0; i < world.backgrounds.size(); i++) {
        const char* framePath = TextFormat("%s/paperBackground%03d.png", "assets/textures/Background", i+1);
        Texture2D frameTexture = LoadTexture(framePath); 
        if(IsTextureValid(frameTexture)) {
            world.backgrounds[i] = frameTexture;
        } else {
            unloadWorld(world);
            return false;
        }
    }
    return true;
};

void unloadWorld(World& world) {
    for(int i = 0; i < world.backgrounds.size(); i++) {
        UnloadTexture(world.backgrounds[i]);
    }
};