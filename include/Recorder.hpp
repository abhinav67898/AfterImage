#pragma once 

#include <vector>
#include <raylib.h>
#include <cstddef>

constexpr float RECORDING_DURATION = 10.0f;
constexpr int SAMPLING_FREQUENCY = 30;
constexpr float SAMPLE_INTERVAL = 1.0f / SAMPLING_FREQUENCY;
constexpr std::size_t MAX_SAMPLES = (RECORDING_DURATION * SAMPLING_FREQUENCY) + 1;

struct MovementRecorder {
    std::vector<Vector2> positions;
    float elapsedTime = 0.0f;
    float sampleTimer = 0.0f;
    Vector2 previousPosition ={0, 0};
};

void startRecording(MovementRecorder& recorder, Vector2 startingPosition);
void updateRecording(MovementRecorder& recorder, Vector2 currentPosition, float dt);
bool isRecordingComplete(const MovementRecorder& recorder);