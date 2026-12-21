#pragma once

#include "Animation.hpp"
#include <raylib.h>

struct Player {
    Vector2 position = {592, 312};
    float speed = 250.0f;
    AnimationState animationState;
};

void updatePlayer(Player& player, float dt, const AnimationClip& clip);
void drawPlayer(const Player& player, const AnimationClip& clip);