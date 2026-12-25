#include "Camera.hpp"
#include "Player.hpp"
#include "World.hpp"

#include <raylib.h>
#include <raymath.h>

void initializeCamera(Camera2D& camera) {
    camera.offset = {
        GetScreenWidth()/2.0f,
        GetScreenHeight()/2.0f
    };
    camera.target = {0.0f, 0.0f};
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;
}

void updateCamera(Camera2D& camera, const Player& player) {
    const Vector2 playerCenter = {
        player.position.x  + PLAYER_WIDTH / 2.0f,
        player.position.y  + PLAYER_HEIGHT / 2.0f
    };
    const float halfWidth = GetScreenWidth() / (2.0f * camera.zoom);
    const float halfHeight = GetScreenHeight() / (2.0f * camera.zoom);

    camera.target.x = Clamp(playerCenter.x, halfWidth, WORLD_WIDTH - halfWidth);
    camera.target.y = Clamp(playerCenter.y, halfHeight, WORLD_HEIGHT - halfHeight);
}