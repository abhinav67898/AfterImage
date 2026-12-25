#pragma once

#include "Animation.hpp"
#include "Player.hpp"
#include "Recorder.hpp"
#include "Ghost.hpp"
#include "World.hpp"
#include "Camera.hpp"
#include "Orb.hpp"

#include <raylib.h>
#include <string>
#include <vector>
#include <array>

enum class GameState {
    PLAYING,
    DYING,
    GAME_OVER
};

struct Game {
    GameState state = GameState::PLAYING;

    Player player;
    
    MovementRecorder movementRecorder;
    std::vector<Ghost> ghosts;

    Camera2D camera;

    std::array<Orb, TOTAL_ORBS> orbs;

    int score = 0;
    int highScore = 0;

    AnimationState deathAnimation;
    bool isDarkMode = false;
};

struct GameResources {
    AnimationClip playerIdle;
    AnimationClip ghostIdle;
    AnimationClip orbIdle;
    AnimationClip deathClip;
    World world;
};

void resetGame(Game& game);
void updateGame(Game& game, const GameResources& resources, float dt);
void drawGame(const Game& game, const GameResources& resources);
bool loadGameResources(GameResources& resources);
void unloadGameResources(GameResources& resources);