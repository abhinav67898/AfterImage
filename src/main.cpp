#include "Animation.hpp"
#include "Player.hpp"

#include <raylib.h>
#include <string>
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
} 


void runFrame() {
    if(IsKeyPressed(KEY_SPACE)) {
        isDarkMode = !isDarkMode; 
    }

    const float dt = GetFrameTime();
    updatePlayer(player, dt, playerIdle);

    BeginDrawing();
            ClearBackground(isDarkMode ? hexToColor("242424") : hexToColor("F5F1E8"));
            DrawFPS(20, 20);
            drawPlayer(player, playerIdle);
    EndDrawing();
}

int main() {

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, TITLE);
    if(!loadAnimation(playerIdle, "assets/Sprites/Player", 12, 24, true)) {
        CloseWindow();
        return 203;
    }
    
    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop(runFrame, 0, true);
    #else

    SetTargetFPS(TARGET_FPS);
    while(!WindowShouldClose()) {
        runFrame();
    }
    #endif
    
    unloadAnimation(playerIdle);
    CloseWindow();
    return 0;
}