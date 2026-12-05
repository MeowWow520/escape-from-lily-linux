// ------------------------------------------------------------
// src/core/GameManager.h
// Created by MeowWow520 on 2026-11-25
// 
// The GameManager class manages the main game loop, scenes,
// and rendering.
// 
// ChatGPT-6.2-Astra Medium assist LoopDance() && 
// GetTimestamp() on 2026-12-03
// ------------------------------------------------------------
#pragma once
#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <iostream>
#include <iomanip>
#include <chrono>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_opengl.h>
#include <nanovg.h>

#include "Scenes/Scenetitle.h"
#include "GameCtx.h"
#include "Object.h"
#include "Input.h"
#include "Scenes/Scene.h"



struct LoopDanceCtx {
    Uint64 lastFrame{0};
    Uint64 now{0};
    int danceTime{200};
    int index{0};
};

class GameManager : public Object {
public:
    GameManager() = default;
    ~GameManager() = default;
    
    int Running();

    int Initialize() override;
    int HandleEvents() override;
    int Update() override;
    int Render() override;
    int Destroy() override;

    std::string GetTimestamp();
    void LoopDance();
protected:

private:
    Scene* m_CurrrentScene{};
    GameCtx m_GameCtx;
    LoopDanceCtx m_LoopCtx;
    glm::ivec2 m_lastLoggedWindowSize{0, 0};
};

#endif // GAMEMANAGER_H
