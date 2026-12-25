#pragma once

#include <raylib.h>

#include "Player.hpp"

void initializeCamera(Camera2D& camera);
void updateCamera(Camera2D& camera, const Player& player);