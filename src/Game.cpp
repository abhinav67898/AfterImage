#include <algorithm>
#include <raylib.h>
#include <cmath>

#include "Game.hpp"

Color hexToColor(std::string hex){
    if(hex[0] == '#') hex.erase(0, 1);
    unsigned int hexValue = std::stoul(hex + "FF", nullptr, 16);
    return GetColor(hexValue);
}


bool loadGameResources(GameResources& resources) {
    if(!initializeWorld(resources.world) 
    || !loadAnimation(resources.playerIdle, "assets/Sprites/Player", 12, 24, true) 
    || !loadAnimation(resources.ghostIdle, "assets/Sprites/Ghost", 12, 24, true) 
    || !loadAnimation(resources.orbIdle, "assets/Sprites/EnergyOrbs", 7, 24, true)
    || !loadAnimation(resources.deathClip, "assets/Sprites/deathAnimation", 4, 8, false)
    || !loadUIResources(resources.ui)) {
        unloadGameResources(resources);
        return false; 
    } else {
        return true;
    }
}

void unloadGameResources(GameResources& resources) {
    unloadAnimation(resources.playerIdle);
    unloadAnimation(resources.ghostIdle);
    unloadWorld(resources.world);
    unloadAnimation(resources.orbIdle);
    unloadAnimation(resources.deathClip);
    unloadUIResources(resources.ui);
}

void resetGame(Game& game) {
    game.state = GameState::PLAYING;
    game.player = Player{};
    game.ghosts.clear();
    game.score = 0;
    resetAnimation(game.deathAnimation);
    initializeCamera(game.camera);
    updateCamera(game.camera, game.player);
    for(int i = 0; i < game.orbs.size(); i++) {
        if(i < NORMAL_ORB_COUNT) {
            spawnOrb(game.orbs[i], OrbType::NORMAL);
        } else {
            spawnOrb(game.orbs[i], OrbType::LARGE);
        }
    }
    startRecording(game.movementRecorder, game.player.position);
}

void updateGame(Game& game, const GameResources& resources, float dt) {
    switch(game.state) {
        case GameState::PLAYING: {
            if(IsKeyPressed(KEY_ESCAPE)) {
                game.state = GameState::PAUSED;
                return;
            }
            updatePlayer(game.player, dt, resources.playerIdle);
            Vector2 playerCenter = {
                game.player.position.x + PLAYER_WIDTH/2.0f,
                game.player.position.y + PLAYER_HEIGHT/2.0f
            };
        
            updateCamera(game.camera, game.player);
            updateRecording(game.movementRecorder, game.player.position, dt);
            for(int i = 0; i < game.orbs.size(); i++) {
                updateOrb(game.orbs[i], dt, resources.orbIdle);
                Vector2 orbCenter = {
                    game.orbs[i].position.x,
                    game.orbs[i].position.y
                };
                if(CheckCollisionCircles(playerCenter, 28, orbCenter, getOrbRadius(game.orbs[i].type))) {
                    game.score += getOrbValue(game.orbs[i].type) * (1 + static_cast<int>(game.ghosts.size()));
                    spawnOrb(game.orbs[i], game.orbs[i].type);
                }
            }
            for(int i = 0; i < game.ghosts.size(); i++) {
                updateGhost(game.ghosts[i], dt, resources.ghostIdle);
                if(CheckCollisionCircles(playerCenter, 28.0f, {game.ghosts[i].position.x + resources.ghostIdle.frames[0].width / 2.0f, game.ghosts[i].position.y + resources.ghostIdle.frames[0].height / 2.0f}, 28.0f)) {
                    if(game.ghosts[i].spawnProtection > 0) {
                        continue;
                    }
                    game.state = GameState::DYING;
                    resetAnimation(game.deathAnimation);
                    game.highScore = std::max(game.highScore, game.score);
                    return;
                }
            }
            if(isRecordingComplete(game.movementRecorder)) {
                spawnGhost(game.ghosts, game.movementRecorder);
                startRecording(game.movementRecorder, game.player.position);
            }
            return;
        }
        case GameState::DYING: {
            updateAnimation(resources.deathClip, game.deathAnimation, dt);
            if(game.deathAnimation.finished) {
                game.state = GameState::GAME_OVER;
            }
            return;
        }
        case GameState::GAME_OVER: {
            if(IsKeyPressed(KEY_R)) {
                resetGame(game);
            }
            return;
        }
        case GameState::MAIN_MENU: {
            const MenuAction action = updateMainMenu(game.menu, resources, dt);
            switch(action) {
                case MenuAction::PLAY:
                    resetGame(game);
                    return;
                case MenuAction::SETTINGS:
                    game.state = GameState::SETTINGS;
                    return;
                case MenuAction::HOW_TO_PLAY:
                    game.state = GameState::HOW_TO_PLAY;
                    return;
                default:
                    return;
            }
        }
        case GameState::SETTINGS: {
            if(IsKeyPressed(KEY_BACKSPACE)) {
                game.state = GameState::MAIN_MENU;
            }
            return;
        }
        case GameState::HOW_TO_PLAY: {
            if(IsKeyPressed(KEY_BACKSPACE)) {
                game.state = GameState::MAIN_MENU;
            }
            return;
        }
        case GameState::PAUSED: {
            switch(updatePauseMenu(game.pauseMenu)) {
                case MenuAction::RESUME: 
                    game.state = GameState::PLAYING;
                    return;
                case MenuAction::RESTART:
                    resetGame(game);
                    return;
                case MenuAction::MAIN_MENU:
                    game.state = GameState::MAIN_MENU;
                    return;
                default:
                    return;
            }
        }
        default:
            return;
    }
}

void drawGame(const Game& game, const GameResources& resources) {
    BeginDrawing();
        ClearBackground(game.isDarkMode ? hexToColor("242424") : hexToColor("F5F1E8"));
        if(game.state == GameState::MAIN_MENU) {
            drawMainMenu(game.menu, resources);
            EndDrawing();
            return;
        }
        if(game.state == GameState::SETTINGS || game.state == GameState::HOW_TO_PLAY) {
            drawWorld(resources.world);

            const char* title = game.state == GameState::SETTINGS ? "COMING SOON :P" : "COMING SOON :)";
                
            const char* backText = "PRESS BACKSPACE TO RETURN";
                
            DrawText(title,(GetScreenWidth() - MeasureText(title, 64)) / 2,100, 64, BLACK);
            
            DrawText(backText, (GetScreenWidth() - MeasureText(backText, 24)) / 2,600, 24, BLACK);
            
            drawCursor(resources.ui);
            
            EndDrawing();
            return;
        }
        BeginMode2D(game.camera);
            drawWorld(resources.world);
            for(int i = 0; i < game.orbs.size(); i++) {
                drawOrb(game.orbs[i], resources.orbIdle);
            }
            for(int i = 0; i < game.ghosts.size(); i++) {
                drawGhost(game.ghosts[i], resources.ghostIdle);
            }
            switch(game.state) {
                case GameState::PAUSED:
                case GameState::PLAYING:
                    drawPlayer(game.player, resources.playerIdle);
                    break;
                case GameState::DYING:
                    drawAnimation(resources.deathClip, game.deathAnimation, game.player.position);
                    break;
                default:
                    break;
            }
        EndMode2D();
        
        if(game.state == GameState::GAME_OVER) {
            const int width = GetScreenWidth();
            const int height = GetScreenHeight();
        
            DrawRectangle(0, 0, width, height, Fade(BLACK, 0.75f));
        
            const char* title = "YOU DIED";
            const char* scoreText = TextFormat("SCORE: %i", game.score);
            const char* highScoreText = TextFormat("BEST: %i", game.highScore);
            const char* restartText = "PRESS [R] TO RETRY";
        
            DrawText(title,
                (width - MeasureText(title, 72)) / 2,
                height / 2 - 130, 72, RED);
            
            DrawText(scoreText,
                (width - MeasureText(scoreText, 32)) / 2,
                height / 2 - 25, 32, RAYWHITE);
            
            DrawText(highScoreText,
                (width - MeasureText(highScoreText, 28)) / 2,
                height / 2 + 20, 28, GOLD);
            
            DrawText(restartText,
                (width - MeasureText(restartText, 24)) / 2,
                height / 2 + 110, 24,
                Fade(RAYWHITE, 0.65f + 0.35f * sinf(GetTime() * 3.0f)));
        } else {
            DrawFPS(20, 20);
    
            const Color debugColor = game.isDarkMode ? WHITE : BLACK;
    
            DrawText(TextFormat("Score: %i", game.score), 20, 45, 20, debugColor);
    
            // DrawText(TextFormat("Recording Time: %.2fs", movementRecorder.elapsedTime), 20, 50, 20, debugColor);
    
            // DrawText(TextFormat("Sample Timer: %.4fs", movementRecorder.sampleTimer), 20, 75, 20, debugColor);
    
            // DrawText(TextFormat("Samples: %zu / %zu", movementRecorder.positions.size(), MAX_SAMPLES), 20, 100, 20, debugColor);
    
            // DrawText(TextFormat("Status: %s", isRecordingComplete(movementRecorder) ? "Complete" : "Recording"), 20, 125, 20, debugColor);
    
            DrawText(TextFormat("Active Ghosts: %zu", game.ghosts.size()), 20, 70, 20, debugColor);
            DrawText(TextFormat("Highest Score: %i", game.highScore), 20, 95, 20, debugColor);
        }
        if(game.state == GameState::PAUSED) {
            drawPauseMenu(game.pauseMenu, resources);
        }
            
    EndDrawing();
}