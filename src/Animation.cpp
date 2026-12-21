#pragma once
#include <vector>
#include <string>
#include <cstring>
#include "Animation.hpp"

bool loadAnimation(AnimationClip& clip, const std::string& folderPath, int frameCount, float fps, bool looping) {
    if(!(fps > 0.0f && frameCount > 0)) {
        return false;
    }

    clip.frames.reserve(clip.frames.size());
    const char* framepath = TextFormat(""); 
}

void updateAnimation() {
}

void drawAnimation() {
}

void resetAnimation() {
}

void unloadAnimation() {
}