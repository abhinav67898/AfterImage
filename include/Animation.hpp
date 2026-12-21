#include <vector>
#include <raylib.h>

struct AnimationClip {
    std::vector<Texture2D> frames;
    float frameDuration = 1.0f/24.0f;
    bool looping = true;
};

struct AnimationState {
    std::size_t currentFrame = 0;
    float elapsedTime = 0.0f;
    bool finished = false; 
};

bool loadAnimation(AnimationClip& clip, const std::string& folderPath, int frameCount, float fps, bool looping);
void updateAnimation();
void drawAnimation();
void resetAnimation();
void unloadAnimation();