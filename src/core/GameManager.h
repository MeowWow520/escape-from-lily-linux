// Created by MeowWow520 on 2026-11-25      

#pragma once
#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "Logger.h"
#include "Scenes/Scenetitle.h"
#include "Object.h"
#include "Scenes/Scene.h"



class GameManager : public Object {
public:
    GameManager() = default;
    ~GameManager() = default;
    
    int Running();

    int Initialize() override;
    int HandleEvents(SDL_Event& event) override;
    int Update() override;
    int Render() override;
    int Destroy() override;

protected:

private:
    Scene* m_CurrrentScene{};
    GameCtx m_GameCtx;
};

#endif // GAMEMANAGER_H