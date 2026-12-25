#pragma once

#include "Animation.hpp"
#include <raylib.h>

constexpr float PLAYER_WIDTH = 96.0f;
constexpr float PLAYER_HEIGHT = 96.0f;

struct Player {
    Vector2 position = {592, 312};
    float speed = 250.0f;
    AnimationState animationState;
};

void updatePlayer(Player& player, float dt, const AnimationClip& clip);
void drawPlayer(const Player& player, const AnimationClip& clip);