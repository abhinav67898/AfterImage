#pragma once 

#include "Animation.hpp"
#include "Recorder.hpp"

#include <vector>
#include <raylib.h>

struct Ghost {
    std::vector<Vector2> recording;
    Vector2 position = {0,0};
    float playbackTime = 0.0f;
    AnimationState animationState;
    float spawnProtection = 0.75f;
};

void spawnGhost(std::vector<Ghost>& ghosts, MovementRecorder& recorder);
void updateGhost(Ghost& ghost, float dt, const AnimationClip& clip);
void drawGhost(const Ghost& ghost, const AnimationClip& clip);