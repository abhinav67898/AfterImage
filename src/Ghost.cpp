#include "Ghost.hpp"
#include "Recorder.hpp"

#include <utility>
#include <cmath>
#include <algorithm>
#include <cstddef>
#include <raymath.h>

void spawnGhost(std::vector<Ghost>& ghosts, MovementRecorder& recorder) {
    if(!isRecordingComplete(recorder) || recorder.positions.empty()) {
        return;
    }
    Ghost ghost;
    ghost.recording = std::move(recorder.positions);
    ghost.position = ghost.recording.front();
    ghost.playbackTime = 0.0f;

    ghosts.push_back(std::move(ghost));
}

void updateGhost(Ghost& ghost, float dt, const AnimationClip& clip) {
    if(ghost.recording.size() <2 ) {
        return;
    }
    ghost.spawnProtection = Clamp(ghost.spawnProtection - dt, 0.0f, 0.75f);
    ghost.playbackTime += dt;
    ghost.playbackTime = std::fmod(ghost.playbackTime, RECORDING_DURATION);
    float SAMPLING_INDEX = (ghost.playbackTime * SAMPLING_FREQUENCY);
    std::size_t currentIndex = std::min(static_cast<std::size_t>(SAMPLING_INDEX), ghost.recording.size() - 2); 
    std::size_t nextIndex = currentIndex + 1;
    float t = SAMPLING_INDEX - currentIndex;
    ghost.position = Vector2Lerp(ghost.recording[currentIndex], ghost.recording[nextIndex], t);
    updateAnimation(clip, ghost.animationState, dt);
}

void drawGhost(const Ghost& ghost, const AnimationClip& clip) {
    drawAnimation(clip, ghost.animationState, ghost.position);
}