// Created by MeowWow520 on 2026-11-27

#include "GameCtx.h"
#include "Logger.h"

#include <SDL3_ttf/SDL_ttf.h>
#include <algorithm>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>



int GameCtx::Initialize() {
    auto& w = m_GameContext.windowCtx;
    w.FPS = 60.0f;
    spdlog::info("FPS be set as 60.0f");
    w.isRunning = false;
    w.logicalSize = glm::vec2(800, 600);
    w.title = "Escape from Lily";

    LOGGER(spdlog::level::info,
        !(w.window = SDL_CreateWindow(w.title,
            static_cast<int>(w.logicalSize.x),
            static_cast<int>(w.logicalSize.y),
            SDL_WINDOW_RESIZABLE)),
        "SDL_CreateWindow()"
    );

    LOGGER(spdlog::level::info, 
        !(w.renderer = SDL_CreateRenderer(w.window, nullptr)),
        "SDL_CreateRenderer()"
    );
    
    if (!w.renderer) {
        SDL_DestroyWindow(w.window);
        w.window = nullptr;
        return -1;
    }
    
    m_GameContext.managerCtx.ttfTextEngine = TTF_CreateRendererTextEngine(w.renderer);
    auto& ttf = m_GameContext.managerCtx.ttfTextEngine;
    LOGGER(spdlog::level::info,
        ttf == nullptr,
        "TTF_CreateRendererTextEngine()"
    );

    LOGGER(spdlog::level::info,
        !SDL_SetRenderLogicalPresentation(
            w.renderer, 800, 600,
            SDL_LOGICAL_PRESENTATION_LETTERBOX
        ),
        "SDL_SetRenderLogicalPresentation()"
    );
    
    w.lastFrameTime = SDL_GetPerformanceCounter();
    w.isRunning = true;
    return 0;
}

int GameCtx::Destroy() {
    auto& w = m_GameContext.windowCtx;
    auto& ttf = m_GameContext.managerCtx.ttfTextEngine;
    w.isRunning = false;
    if (ttf)        {
        TTF_DestroyRendererTextEngine(ttf);
        ttf = nullptr;
    }
    spdlog::info("Destoryed GameCtx.managerCtx.ttfTextEngine");
    if (w.renderer) { SDL_DestroyRenderer(w.renderer); w.renderer = nullptr; }
    spdlog::info("Destoryed GameCtx.windowCtx.renderer");
    if (w.window)   { SDL_DestroyWindow(w.window);     w.window = nullptr; }
    spdlog::info("Destoryed GameCtx.windowCtx.window");
    return 0;
}

void GameCtx::BeginFrame() {
    auto& w = m_GameContext.windowCtx;

    const Uint64 now = SDL_GetPerformanceCounter();
    const float dt = static_cast<float>(now - w.lastFrameTime) /
                     static_cast<float>(SDL_GetPerformanceFrequency());

    w.deltatime = std::min(dt, 0.1f);
    w.lastFrameTime = now;
}

void GameCtx::EndFrame() {
    auto& w = m_GameContext.windowCtx;

    if (w.FPS <= 0.0f)
        return;

    const Uint64 frequency = SDL_GetPerformanceFrequency();
    const Uint64 targetTicks = static_cast<Uint64>(
        static_cast<double>(frequency) / static_cast<double>(w.FPS));
    const Uint64 elapsed = SDL_GetPerformanceCounter() - w.lastFrameTime;

    if (elapsed < targetTicks) {
        const Uint64 remainNs = static_cast<Uint64>(
            static_cast<double>(targetTicks - elapsed) * 1.0e9 /
            static_cast<double>(frequency));
        SDL_DelayPrecise(remainNs);
    }
}
