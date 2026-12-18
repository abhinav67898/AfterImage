#include <raylib.h>
#include <string>

Color hexToColor(std::string hex){
    if(hex[0] == '#') hex.erase(0, 1);
    unsigned int hexValue = std::stoul(hex + "FF", nullptr, 16);
    return GetColor(hexValue);
}

bool isDarkMode = false;


void runFrame() {
    if(IsKeyPressed(KEY_SPACE)) {
        isDarkMode = !isDarkMode; 
    }
}

int main() {
    constexpr int WINDOW_WIDTH = 1280;
    constexpr int WINDOW_HEIGHT = 720;
    constexpr int TARGET_FPS = 60;
    constexpr const char* TITLE = "AFTERIMAGE";

    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, TITLE);
    SetTargetFPS(TARGET_FPS);


    while(!WindowShouldClose()) {
        runFrame();
        BeginDrawing();
            ClearBackground(isDarkMode ? hexToColor("242424") : hexToColor("F5F1E8"));
            DrawFPS(20, 20);
            DrawText(TITLE, (GetScreenWidth() - MeasureText(TITLE, 60)) / 2, (GetScreenHeight() - 60)/2, 60, isDarkMode ? hexToColor("F5F1E8") : hexToColor("242424"));

        EndDrawing();
    }
    
    CloseWindow();

    return 0;
}