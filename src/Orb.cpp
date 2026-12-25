#include <raylib.h>

#include "Animation.hpp"
#include "Orb.hpp"
#include "World.hpp"

float getOrbRadius(OrbType type) {
    switch(type) {
        case OrbType::LARGE: {
            return 30.0f;
        }
        case OrbType::NORMAL: {
            return 18.0f;
        }
        default: 
            return 18.0f;
    }
}

int getOrbValue(OrbType type) {
    switch(type) {
        case OrbType::LARGE: {
            return 10;
        }
        case OrbType::NORMAL: {
            return 1;
        }
        default:
            return 1;
    }
}

float getOrbSize(OrbType type) {
    switch(type) {
        case OrbType::LARGE: {
            return 72.0f;
        }
        case OrbType::NORMAL: {
            return 48.0f;
        }
        default:
            return 48.0f;
    }
}

void spawnOrb(Orb& orb, OrbType type) {
    orb.type = type;
    const float padding = getOrbSize(type) / 2.0f;
    int x = GetRandomValue((int)padding, (int)(WORLD_WIDTH - padding));
    int y = GetRandomValue((int)padding, (int)(WORLD_HEIGHT - padding));
    orb.position.x = static_cast<float>(x);
    orb.position.y = static_cast<float>(y);
    resetAnimation(orb.animationState);
}

void updateOrb(Orb& orb, float dt, const AnimationClip& clip) {
    updateAnimation(clip, orb.animationState, dt);
}

void drawOrb(const Orb& orb, const AnimationClip& clip) {
    if(clip.frames.empty() || orb.animationState.currentFrame >= clip.frames.size()) {
        return;
    }
    float orbSize = getOrbSize(orb.type);
    Texture2D corresspondingTexture = clip.frames[orb.animationState.currentFrame];
    Rectangle sourceRec = {0, 0, static_cast<float>(corresspondingTexture.height), static_cast<float>(corresspondingTexture.height)};
    Rectangle destRec = {orb.position.x, orb.position.y, orbSize, orbSize};
    DrawTexturePro(corresspondingTexture, sourceRec, destRec, {orbSize/2.0f, orbSize/2.0f}, 0.0f, WHITE);
}