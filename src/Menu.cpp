#include <raylib.h>
#include <cmath>

#include "Menu.hpp"
#include "Game.hpp"

void initializeMenu(MainMenu& menu) {
    constexpr float buttonWidth = 320.0f;
    constexpr float buttonHeight = 90.0f;
    const float buttonX = (GetScreenWidth() - buttonWidth) / 2.0f;

    menu.playButton.text = "PLAY";
    menu.playButton.bounds = {buttonX, 285, buttonWidth, buttonHeight};
    
    menu.howToPlayButton.text = "HOW TO PLAY";
    menu.howToPlayButton.bounds = {buttonX, 390, buttonWidth, buttonHeight};
    
    menu.settingsButton.text = "SETTINGS";
    menu.settingsButton.bounds = {buttonX, 495, buttonWidth, buttonHeight};
};

MenuAction updateMainMenu(MainMenu& menu, const GameResources& resources, float dt) {
    menu.elapsedTime += dt;
    updateAnimation(resources.playerIdle, menu.playerAnimation, dt);
    updateAnimation(resources.ghostIdle, menu.ghostAnimation, dt);
    if(updateButtons(menu.playButton)) {
        return MenuAction::PLAY;
    } 
    if(updateButtons(menu.howToPlayButton)) {
        return MenuAction::HOW_TO_PLAY;
    }
    if(updateButtons(menu.settingsButton)) {
        return MenuAction::SETTINGS;
    }
    return MenuAction::NONE;
}

void drawMainMenu(const MainMenu& menu, const GameResources& resources) {
    drawWorld(resources.world);

    DrawTextureEx(resources.ui.logo, {340, 40}, static_cast<float>(std::sin(menu.elapsedTime * 1.5) * 2), 1.0f, WHITE);

    drawButton(menu.playButton, resources.ui);
    drawButton(menu.howToPlayButton, resources.ui);
    drawButton(menu.settingsButton, resources.ui);

    DrawTextureEx(resources.ui.arrow, {static_cast<float>(365 + std::sin(menu.elapsedTime * 4) * 8), 300}, 0.0f,  1.0f, WHITE);
    DrawTextureEx(resources.ui.underline, {440, 225}, 0.0f,  1.0f, WHITE);
    DrawTextureEx(resources.ui.skull, {1050, 480}, 0.0f,  1.0f, WHITE);
    DrawTextureEx(resources.ui.tally, {100, 120}, 0.0f,  1.0f, WHITE);
    drawAnimation(resources.playerIdle, menu.playerAnimation, {220, 420});
    drawAnimation(resources.ghostIdle, menu.ghostAnimation, {950, static_cast<float>(240 + std::sin(menu.elapsedTime * 2) * 12)});

    drawCursor(resources.ui);
}

void initializePauseMenu(PauseMenu& menu) {
    constexpr float buttonWidth = 320.0f;
    constexpr float buttonHeight = 90.0f;
    const float buttonX = (GetScreenWidth() - buttonWidth) / 2.0f;

    menu.resumeButton.text = "RESUME";
    menu.resumeButton.bounds = {buttonX, 220, buttonWidth, buttonHeight};
    
    menu.restartButton.text = "RESTART";
    menu.restartButton.bounds = {buttonX, 325, buttonWidth, buttonHeight};
    
    menu.mainMenuButton.text = "MAIN MENU";
    menu.mainMenuButton.bounds = {buttonX, 430, buttonWidth, buttonHeight};
}

MenuAction updatePauseMenu(PauseMenu& menu) {
    if(IsKeyPressed(KEY_ESCAPE)) {
        return MenuAction::RESUME;
    }
    if(updateButtons(menu.resumeButton)) {
        return MenuAction::RESUME;
    } 
    if(updateButtons(menu.restartButton)) {
        return MenuAction::RESTART;
    }
    if(updateButtons(menu.mainMenuButton)) {
        return MenuAction::MAIN_MENU;
    }
    return MenuAction::NONE;
}

void drawPauseMenu(const PauseMenu& menu, const GameResources& resources) {
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.65f));

    DrawTextEx(resources.ui.handwrittenFont, "PAUSED", {20, 20}, 64, 2.0f, WHITE);
    drawButton(menu.resumeButton, resources.ui);
    drawButton(menu.restartButton, resources.ui);
    drawButton(menu.mainMenuButton, resources.ui);

    drawCursor(resources.ui);
}