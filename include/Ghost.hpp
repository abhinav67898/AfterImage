#pragma once 

#include "Animation.hpp"

#include <vector>
#include <raylib.h>

struct Ghost {
    std::vector<Vector2> recording;
    Vector2 position = {0,0};
    float playbackTime = 0.0f;
    AnimationState animationState;
};