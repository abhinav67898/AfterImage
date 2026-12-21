#include "Animation.hpp"

#include <vector>
#include <string>

bool loadAnimation(AnimationClip& clip, const std::string& folderPath, int frameCount, float fps, bool looping) {
    if(!(fps > 0.0f && frameCount > 0 && !folderPath.empty() && clip.frames.empty())) {
        return false;
    }

    clip.frames.reserve(frameCount);
    for(int i = 0; i < frameCount; i++) {
        const char* framePath = TextFormat("%s/frame%04d.png", folderPath.c_str(), i);
        Texture2D frameTexture = LoadTexture(framePath); 
        if(IsTextureValid(frameTexture)) {
            clip.frames.push_back(frameTexture);
        } else {
            unloadAnimation(clip);
            return false;
        }
    }
    clip.frameDuration = 1.0f/fps;
    clip.looping = looping; 
    return true;
}

void updateAnimation(const AnimationClip& clip, AnimationState& state, float dt) {
    if(state.finished == true || clip.frames.empty()){
        return;
    }
    state.elapsedTime += dt;
    while(state.elapsedTime >= clip.frameDuration) {
        state.elapsedTime -= clip.frameDuration;
        state.currentFrame++;
        if(state.currentFrame >= clip.frames.size()) {
            if(clip.looping) {
                state.currentFrame = 0;
            }
            else {
                state.currentFrame = clip.frames.size() - 1;
                state.finished = true;
                break;
            }
        }
    }
}

void drawAnimation(const AnimationClip& clip, const AnimationState& state, Vector2 position) {
    if(clip.frames.empty())
        return;
    
    if(state.currentFrame < clip.frames.size()) {
        Texture2D textureToRender = clip.frames[state.currentFrame];
        DrawTextureV(textureToRender, position, WHITE);
    }
    return;
}

void resetAnimation(AnimationState& state) {
    state.currentFrame = 0;
    state.elapsedTime = 0.0f;
    state.finished = false;
    return;
}

void unloadAnimation(AnimationClip& clip) {
    for(int i = 0; i < clip.frames.size(); i++) {
        UnloadTexture(clip.frames[i]);
    }
    clip.frames.clear();
}