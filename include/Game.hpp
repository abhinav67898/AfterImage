#pragma once

#include "Animation.hpp"
#include "Player.hpp"
#include "Recorder.hpp"
#include "Ghost.hpp"
#include "World.hpp"
#include "Camera.hpp"
#include "Orb.hpp"
#include "UI.hpp"
#include "Menu.hpp"

#include <raylib.h>
#include <string>
#include <vector>
#include <array>

enum class GameState {
    PLAYING,
    DYING,
    GAME_OVER,
    MAIN_MENU,
    PAUSED,
    SETTINGS,
    HOW_TO_PLAY
};


struct Game {
    GameState state = GameState::MAIN_MENU;

    Player player;
    
    MovementRecorder movementRecorder;
    std::vector<Ghost> ghosts;

    Camera2D camera;

    std::array<Orb, TOTAL_ORBS> orbs;

    int score = 0;
    int highScore = 0;

    AnimationState deathAnimation;
    bool isDarkMode = false;

    MainMenu menu;
    PauseMenu pauseMenu;
};

struct GameResources {
    AnimationClip playerIdle;
    AnimationClip ghostIdle;
    AnimationClip orbIdle;
    AnimationClip deathClip;
    World world;

    UIResources ui;
};

void resetGame(Game& game);
void updateGame(Game& game, const GameResources& resources, float dt);
void drawGame(const Game& game, const GameResources& resources);
bool loadGameResources(GameResources& resources);
void unloadGameResources(GameResources& resources);
Color hexToColor(std::string hex);