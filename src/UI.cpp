#include <raylib.h>
#include "UI.hpp"
#include <array>
#include "Game.hpp"

static std::array<Texture2D*, 11> getUIResources(UIResources& ui) {
    return {
        &ui.buttonNormal,
        &ui.buttonHover,
        &ui.arrow,
        &ui.cross,
        &ui.scribble,
        &ui.pause,
        &ui.skull,
        &ui.tally,
        &ui.underline,
        &ui.cursor,
        &ui.logo
    };
}

bool loadUIResources(UIResources& ui) {
    ui.buttonNormal = LoadTexture("assets/UI/buttons/buttonNormal.png");
    ui.buttonHover = LoadTexture("assets/UI/buttons/buttonHover.png");

    ui.arrow = LoadTexture("assets/UI/decorations/arrow.png");
    ui.cross = LoadTexture("assets/UI/decorations/cross.png");
    ui.pause = LoadTexture("assets/UI/decorations/pause.png");
    ui.scribble = LoadTexture("assets/UI/decorations/scribble.png");
    ui.skull = LoadTexture("assets/UI/decorations/skull.png");
    ui.tally = LoadTexture("assets/UI/decorations/tally.png");
    ui.underline = LoadTexture("assets/UI/decorations/underline.png");
    
    ui.cursor = LoadTexture("assets/UI/cursor/cursor.png");
    ui.logo = LoadTexture("assets/UI/logo/logo.png");

    ui.handwrittenFont = LoadFontEx("assets/fonts/Schoolbell-Regular.ttf", 64, nullptr, 0);

    if(!IsFontValid(ui.handwrittenFont)) {
        unloadUIResources(ui);
        return false;
    }

    for(const auto* texture: getUIResources(ui)) {
        if(!IsTextureValid(*texture)) {
            unloadUIResources(ui);
            return false;
        }
    }
    return true;
}

void unloadUIResources(UIResources& ui) {
    for(auto* texture : getUIResources(ui)) {
        if(IsTextureValid(*texture)) {
            UnloadTexture(*texture);
        }
        *texture = {};
    }
    if(IsFontValid(ui.handwrittenFont)) {
        UnloadFont(ui.handwrittenFont);
    }
}

bool updateButtons(Button& button) {
    Vector2 mousePosition = GetMousePosition();
    button.hovered = CheckCollisionPointRec(mousePosition, button.bounds);

    if(button.hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        button.pressed = true;
    }
    if(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        bool clicked = (button.hovered && button.pressed);
        button.pressed = false;
        return clicked;
    }
    return false;
}

void drawButton(const Button& button, const UIResources& ui) {  
    Texture2D buttonTexure = button.hovered ? ui.buttonHover : ui.buttonNormal;
    float scale = (button.pressed && button.hovered) ? 0.95f : 1.0f;
    float width = button.bounds.width * scale;
    float height = button.bounds.height * scale;
    Vector2 buttonCenter = {
        button.bounds.x + button.bounds.width / 2.0f,
        button.bounds.y + button.bounds.height / 2.0f
    };
    DrawTexturePro(buttonTexure, {0, 0, static_cast<float>(buttonTexure.width), static_cast<float>(buttonTexure.height)}, {buttonCenter.x, buttonCenter.y, width, height}, {width/2.0f, height/2.0f}, 0.0f, WHITE);
    Vector2 textDimensions = MeasureTextEx(ui.handwrittenFont, button.text.c_str(), 36, 2.0f);
    DrawTextEx(ui.handwrittenFont, button.text.c_str(), {(buttonCenter.x - textDimensions.x/2), (buttonCenter.y - textDimensions.y/2)}, 36, 2.0f, button.hovered ? hexToColor("C93636") : hexToColor("242424"));
}

void drawCursor(const UIResources& ui) {
    Vector2 mousePosition = GetMousePosition();
    DrawTextureV(ui.cursor, mousePosition, WHITE);
}