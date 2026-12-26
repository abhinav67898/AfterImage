#include <raylib.h>

#include "Menu.hpp"
#include "Game.hpp"

void initializeMenu(MainMenu& menu) {
    menu.playButton.bounds.x = (GetScreenWidth() - menu.playButton.bounds.width) / 2.0f;
    menu.playButton.bounds.y = 285;
    menu.playButton.text = "PLAY";
    
    menu.howToPlayButton.bounds.x = (GetScreenWidth() - menu.howToPlayButton.bounds.width) / 2.0f;
    menu.playButton.bounds.y = 390;
    menu.howToPlayButton.text = "HOW TO PLAY";
    
    menu.settingsButton.bounds.x = (GetScreenWidth() - menu.settingsButton.bounds.width) / 2.0f;
    menu.settingsButton.bounds.y = 495;
    menu.settingsButton.text = "SETTINGS";
};

MenuAction updateMainMenu(MainMenu& menu, const GameResources& resources, float dt) {
    menu.elapsedTime += dt;
    updateAnimation(resources.playerIdle, menu.playerAnimation, dt);
    updateAnimation(resources.ghostIdle, menu.ghostAnimation, dt);
    if(menu.playButton.pressed) {
        return MenuAction::PLAY;
    } 
    if(menu.howToPlayButton.pressed) {
        return MenuAction::HOW_TO_PLAY;
    }
    if(menu.settingsButton.pressed) {
        return MenuAction::SETTINGS;
    }
}

void drawMainMenu(const MainMenu& menu, const GameResources& resources) {
    drawWorld(resources.world);

    DrawTextureEx(resources.ui.logo, {340, 40}, 0.0f, 1.0f, WHITE);

    drawButton(menu.playButton, resources.ui);
    drawButton(menu.howToPlayButton, resources.ui);
    drawButton(menu.settingsButton, resources.ui);

    drawTextureEx()
}