#pragma once

#include <raylib.h>
#include "Animation.hpp"
#include "UI.hpp"

struct MainMenu {
    Button playButton;
    Button settingsButton;
    Button howToPlayButton;
    AnimationState playerAnimation;
    AnimationState ghostAnimation;
    float elapsedTime = 0.0f;
};

enum MenuAction {
    NONE,
    PLAY,
    SETTINGS,
    HOW_TO_PLAY
};

void initializeMenu(MainMenu& menu);
MenuAction updateMainMenu(MainMenu& menu, const GameResources& resources, float dt);
void drawMainMenu(const MainMenu& menu, const GameResources& resources);