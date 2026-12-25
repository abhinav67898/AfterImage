#include "Player.hpp"
#include "Animation.hpp"
#include "World.hpp"

#include <raymath.h>

void updatePlayer(Player& player, float dt, const AnimationClip& clip) {
    Vector2 direction = {0, 0};
    if(IsKeyDown(KEY_W)) {
        direction += {0, -1};
    }
    if(IsKeyDown(KEY_A)) {
        direction += {-1, 0};
    }
    if(IsKeyDown(KEY_S)) {
        direction += {0, 1};
    }
    if(IsKeyDown(KEY_D)) {
        direction += {1, 0 };
    }
    if(Vector2Length(direction) > 0) {
        direction =  Vector2Normalize(direction);
        player.position = Vector2Add(Vector2Scale(direction, player.speed * dt), player.position);
    }

    player.position.x = Clamp(player.position.x, 0.0f, WORLD_WIDTH - clip.frames[0].width);
    player.position.y = Clamp(player.position.y, 0.0f, WORLD_HEIGHT - clip.frames[0].height);

    updateAnimation(clip, player.animationState, dt);
}

void drawPlayer(const Player& player, const AnimationClip& clip) {
    drawAnimation(clip, player.animationState, player.position);
}