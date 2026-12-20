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
} 


void runFrame() {
    if(IsKeyPressed(KEY_SPACE)) {
        isDarkMode = !isDarkMode; 
    }

    BeginDrawing();
            ClearBackground(isDarkMode ? hexToColor("242424") : hexToColor("F5F1E8"));
            DrawFPS(20, 20);
            DrawText(TITLE, (GetScreenWidth() - MeasureText(TITLE, 60)) / 2, (GetScreenHeight() - 60)/2, 60, isDarkMode ? hexToColor("F5F1E8") : hexToColor("242424"));

    EndDrawing();
}

int main() {

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, TITLE);
    SetTargetFPS(TARGET_FPS);

    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop(runFrame, 0, true);
    #else
    while(!WindowShouldClose()) {
        runFrame();
    }
    #endif
    
    CloseWindow();

    return 0;
}