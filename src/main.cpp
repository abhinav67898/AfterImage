#include "Animation.hpp"
#include "Player.hpp"
#include "Recorder.hpp"
#include "Ghost.hpp"
#include "World.hpp"
#include "Camera.hpp"

#include <raylib.h>
#include <string>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

Color hexToColor(std::string hex){
    if(hex[0] == '#') hex.erase(0, 1);
    unsigned int hexValue = std::stoul(hex + "FF", nullptr, 16);
    return GetColor(hexValue);
}

namespace {
    constexpr int WINDOW_WIDTH = 1280;
    constexpr int WINDOW_HEIGHT = 720;
    constexpr int TARGET_FPS = 60;
    constexpr const char* TITLE = "AFTERIMAGE";
    bool isDarkMode = false;

    AnimationClip playerIdle;
    Player player;
    
    MovementRecorder movementRecorder;
    std::vector<Ghost> ghosts;
    AnimationClip ghostIdle;

    Camera2D camera;

    World world;
} 


void runFrame() {
    if(IsKeyPressed(KEY_SPACE)) {
        isDarkMode = !isDarkMode; 
    }
    
    const float dt = GetFrameTime();
    updatePlayer(player, dt, playerIdle);
    updateCamera(camera, player);
    updateRecording(movementRecorder, player.position, dt);
    for(int i = 0; i < ghosts.size(); i++) {
        updateGhost(ghosts[i], dt, ghostIdle);
    }
    if(isRecordingComplete(movementRecorder)) {
        spawnGhost(ghosts, movementRecorder);
        startRecording(movementRecorder, player.position);
    }
    
    BeginDrawing();
            ClearBackground(isDarkMode ? hexToColor("242424") : hexToColor("F5F1E8"));
            BeginMode2D(camera);
                drawWorld(world);
                DrawFPS(20, 20);
                for(int i = 0; i < ghosts.size(); i++) {
                    drawGhost(ghosts[i], ghostIdle);
                }
                drawPlayer(player, playerIdle);
            EndMode2D();
            const Color debugColor = isDarkMode ? WHITE : BLACK;

            DrawText(TextFormat("Recording Time: %.2fs", movementRecorder.elapsedTime), 20, 50, 20, debugColor);
            
            DrawText(TextFormat("Sample Timer: %.4fs", movementRecorder.sampleTimer), 20, 75, 20, debugColor);
            
            DrawText(TextFormat("Samples: %zu / %zu", movementRecorder.positions.size(), MAX_SAMPLES), 20, 100, 20, debugColor);
            
            DrawText(TextFormat("Status: %s", isRecordingComplete(movementRecorder) ? "Complete" : "Recording"), 20, 125, 20, debugColor);

            DrawText(TextFormat("Active Ghosts: %zu", ghosts.size()), 20, 150, 20, debugColor);
    EndDrawing();
}
        
int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, TITLE);
    initializeCamera(camera);
    initializeWorld(world);
    
    if(!loadAnimation(playerIdle, "assets/Sprites/Player", 12, 24, true) || !loadAnimation(ghostIdle, "assets/Sprites/Ghost", 12, 24, true)) {
        CloseWindow();
        return 203;
    }

    startRecording(movementRecorder, player.position);
    
    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop(runFrame, 0, true);
    #else

    SetTargetFPS(TARGET_FPS);
    while(!WindowShouldClose()) {
        runFrame();
    }
    #endif
    
    unloadAnimation(playerIdle);
    unloadAnimation(ghostIdle);
    unloadWorld(world);
    CloseWindow();
    return 0;
}