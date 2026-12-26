#pragma once

#include <raylib.h>
#include <string>

struct UIResources {
    Texture2D buttonNormal = {};
    Texture2D buttonHover = {};
    Texture2D arrow = {};
    Texture2D cross = {};
    Texture2D pause = {};
    Texture2D scribble = {};
    Texture2D skull = {};
    Texture2D tally = {};
    Texture2D underline = {};
    Texture2D logo = {};
    Texture2D cursor = {};

    Font handwrittenFont = {};
};

struct Button {
    Rectangle bounds;
    std::string text = "";
    bool hovered = false;
    bool pressed = false;
};

bool loadUIResources(UIResources& ui);
void unloadUIResources(UIResources& ui);

bool updateButtons(Button& button);
void drawButton(const Button& button, const UIResources& ui);

void drawCursor(const UIResources& ui);