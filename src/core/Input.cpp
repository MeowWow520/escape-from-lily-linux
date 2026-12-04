// ------------------------------------------------------------
// src/core/Input.cpp
// Created by MeowWow520 on 2026-12-04
// ------------------------------------------------------------
#include "Input.h"



int Input::HandleKeyBoardEvent() {
    // Handle keyboard events here
    return 0;
};

int Input::HandleMouseEvent() {
    SDL_Event event = GameContext().managerCtx.event;
    if (event.type == SDL_EVENT_MOUSE_MOTION) {
        if (m_bIsLogMouseMotion)
            spdlog::trace("`SDL_EVENT_MOUSE_MOTION received mouse is in ({}, {})",
                event.motion.x,
                event.motion.y
            );
        else {
            // do sth.
        }
    } 
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
            event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (m_bIsLogMouseClick)
            spdlog::debug("Mouse button {} {} at ({:.1f}, {:.1f})",
                event.button.button,
                event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? "pressed" : "released",
                event.button.x, event.button.y
            );
        else {
            // do sth.
        }
    }
    return 0;
};

int Input::HandleGameControllerEvent() {
    // Handle game controller events here
    return 0;
};