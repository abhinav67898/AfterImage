#include "Recorder.hpp"

#include <raylib.h>
#include <raymath.h>

void startRecording(MovementRecorder& recorder, Vector2 startingPosition) {
    recorder.positions.clear();
    recorder.positions.reserve(MAX_SAMPLES);
    recorder.elapsedTime = 0.0f;
    recorder.sampleTimer = 0.0f;
    recorder.positions.push_back(startingPosition);
    recorder.previousPosition = startingPosition;
};

void updateRecording(MovementRecorder& recorder, Vector2 currentPosition, float dt) {
    if(isRecordingComplete(recorder) || dt <= 0) {
        return;
    }
    recorder.elapsedTime += dt;
    recorder.sampleTimer += dt;

    while(recorder.sampleTimer >= SAMPLE_INTERVAL && !isRecordingComplete(recorder)) {
        recorder.sampleTimer -= SAMPLE_INTERVAL;
        const float t = 1.0f - (recorder.sampleTimer/dt);
        recorder.positions.push_back(Vector2Lerp(recorder.previousPosition, currentPosition, t));
    }
    recorder.previousPosition = currentPosition;
};

bool isRecordingComplete(const MovementRecorder& recorder) {
    return (recorder.positions.size() >= MAX_SAMPLES);
};