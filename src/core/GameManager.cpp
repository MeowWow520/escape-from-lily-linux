// Created by MeowWow520 on 2026-11-26

#include "GameManager.h"
#include "Logger.h"
#include "Scenes/Scenetitle.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>



int GameManager::Initialize() {
    LOGGER(
        spdlog::level::info,
        !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO),
        "SDL_Init()"
    );
    LOGGER(spdlog::level::info, !TTF_Init(), "TTF_Init()");

    LOGGER(
        spdlog::level::info,
        (m_GameCtx.Initialize() != 0),
        "GameManager.m_GameCtx.IniInitialize()"
    );
    
    AttachGameContext(m_GameCtx.GetGameContext());
    m_CurrrentScene = new Scenetitle();
    m_CurrrentScene->AttachGameContext(m_GameCtx.GetGameContext());
    LOGGER(
        spdlog::level::info,
        !(m_CurrrentScene->Initialize() == 0),
        "m_CurrrentScene.Initialize()"
    );
    spdlog::info("m_CurrrentScene is {} now", m_CurrrentScene->GetScenePrama().sceneName);
    return 0;
}

int GameManager::Running() {
    SDL_Event event;
    spdlog::info("Entering main looooooooop ......");
    while (Context().windowCtx.isRunning) {
        m_GameCtx.BeginFrame();
        HandleEvents(event);
        Update();
        Render();
        m_GameCtx.EndFrame();
    }
    Destroy();
    return 0;
}

int GameManager::HandleEvents(SDL_Event& event) {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            Context().windowCtx.isRunning = false;
        }
    }
    return 0;
}

int GameManager::Update() {
    m_CurrrentScene->Update();
    return 0;
}
int GameManager::Render() {
    SDL_Renderer* renderer = Context().windowCtx.renderer;
    if (renderer == nullptr) {
        spdlog::warn("GameManager.m_GameCtx.windowCtx.renderer is a nullptr!");
        return -1;
    }
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 0xff, 0xc8, 0xdd, 0xff);
    m_CurrrentScene->Render();
    SDL_RenderPresent(renderer);
    return 0;
}
int GameManager::Destroy() {
    if (m_CurrrentScene != nullptr) {
        m_CurrrentScene->Destroy();
        delete m_CurrrentScene;
        m_CurrrentScene = nullptr;
    }
    m_GameCtx.Destroy();
    TTF_Quit();
    SDL_Quit();
    return 0;
}
