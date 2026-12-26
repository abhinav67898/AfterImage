#include "Game.hpp"

#include <raylib.h>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace {
    constexpr int WINDOW_WIDTH = 1280;
    constexpr int WINDOW_HEIGHT = 720;
    constexpr int TARGET_FPS = 60;
    constexpr const char* TITLE = "AFTERIMAGE";
    
    Game game;
    GameResources resources;
} 


void runFrame() {
    if(IsKeyPressed(KEY_SPACE)) {
        game.isDarkMode = !game.isDarkMode; 
    }
    
    const float dt = GetFrameTime();
    updateGame(game, resources, dt);
    drawGame(game, resources);
}
        
int main() {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, TITLE);
    SetExitKey(KEY_NULL);
    if(!loadGameResources(resources)) {
        CloseWindow();
        return 204;
    }

    initializePauseMenu(game.pauseMenu);
    initializeMenu(game.menu);
    HideCursor();
    
    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop(runFrame, 0, true);
    #else

    SetTargetFPS(TARGET_FPS);
    while(!WindowShouldClose()) {
        runFrame();
    }
    #endif

    unloadGameResources(resources);
    CloseWindow();
    return 0;
}