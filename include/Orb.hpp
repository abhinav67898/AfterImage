#pragma once

#include <raylib.h>

#include "Animation.hpp"

constexpr std::size_t NORMAL_ORB_COUNT = 60;
constexpr std::size_t LARGE_ORB_COUNT = 5;
constexpr std::size_t TOTAL_ORBS = NORMAL_ORB_COUNT + LARGE_ORB_COUNT;

enum class OrbType {
    NORMAL,
    LARGE
};

struct Orb {
    Vector2 position; 
    OrbType type;
    AnimationState animationState;
};

float getOrbRadius(OrbType type);
int getOrbValue(OrbType type);
float getOrbSize(OrbType type);
void spawnOrb(Orb& orb, OrbType type);
void updateOrb(Orb& orb, float dt, const AnimationClip& clip);
void drawOrb(const Orb& orb, const AnimationClip& clip);