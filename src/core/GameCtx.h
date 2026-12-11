// ------------------------------------------------------------
// src/core/GameCtx.h
// Created by MeowWow520 on 2026-11-27
//
// GameCtx class manages the game context, including window
// and rendering context.
// ------------------------------------------------------------

#pragma once
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#ifndef GAMECTX_H
#define GAMECTX_H

#include <nanovg.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_video.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/spdlog.h>
#include <glm/glm.hpp>
#include <glm/fwd.hpp>



struct GameWindowCtx {
    // main window is running
    bool isRunning{false};
    float FPS{60.0f};
    // window title
    const char* title{"thereisnotitle"};
    float deltatime{0};
    Uint64 lastFrameTime{0};
    // origial window size
    glm::vec2 logicalSize{0,0};
    glm::vec2 resizedSize{0,0};
    SDL_Window* window{nullptr};
    SDL_Renderer* renderer{nullptr};
    SDL_GLContext glContext{nullptr};
};
struct GameManagerCtx {
    NVGcontext* nvgContext{nullptr};
    SDL_Event event;
    // some other ctx shared between game classes
}; 
struct GameContext {
    GameWindowCtx windowCtx;
    GameManagerCtx managerCtx;
};

class GameCtx {
public:
    GameCtx() = default;
    ~GameCtx() = default;
    GameCtx(const GameCtx&) = delete;
    GameCtx& operator=(const GameCtx&) = delete;

    GameContext& GetGameContext() { return m_GameContext; }
    const GameContext& GetGameContext() const { return m_GameContext; }

    int Initialize();
    int Destroy();

    void BeginFrame();
    void EndFrame();

private:
    GameContext m_GameContext{};
};

#endif // GAMECTX_H