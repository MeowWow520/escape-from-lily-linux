// ------------------------------------------------------------
// src/core/GameManager.cpp
// Created by MeowWow520 on 2026-11-26
// ------------------------------------------------------------
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_opengl.h>
#include <nanovg.h>
#include <algorithm>

#include "GameManager.h"
#include "GameCtx.h"



int GameManager::Initialize() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        spdlog::error("Failed to initialize SDL: {}", SDL_GetError());
        return -1;
    } else {
        spdlog::debug("SDL initialized successfully");
    };
    if (!TTF_Init()) {
        spdlog::error("Failed to initialize TTF: {}", SDL_GetError());
        return -1;
    } else {
        spdlog::debug("TTF initialized successfully");
    };

    if (m_GameCtx.Initialize() != 0) {
        spdlog::error("Game context initialization failed");
        Destroy();
        return -1;
    } else {
        spdlog::debug("Game context initialized successfully");
    };

    AttachGameContext(m_GameCtx.GetGameContext());
    spdlog::debug("GameManager attached to shared game context");

    m_CurrrentScene = new Scenetitle();
    m_CurrrentScene->AttachGameContext(Context());
    if (m_CurrrentScene->Initialize() != 0) {
        spdlog::error("Scene initialization failed");
        Destroy();
        return -1;
    } else {
        spdlog::debug("Scene initialized successfully");
        spdlog::info("Current scene: {}",
            m_CurrrentScene->GetScenePrama().sceneName
        );
    };

    return 0;
};

int GameManager::Running() {
    m_LoopCtx.lastFrame = SDL_GetTicks();
    while (Context().windowCtx.isRunning) {
        m_GameCtx.BeginFrame();
        LoopDance();
        if (HandleEvents() != 0 ||
            Update()       != 0 ||
            Render()       != 0   ) {
            spdlog::error("Game loop event handling, update or render failed");
            Destroy();
            return -1;
        }
        m_GameCtx.EndFrame();
    };
    Destroy();
    return 0;
};

int GameManager::HandleEvents() {
    auto& event = Context().managerCtx.event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            Context().windowCtx.isRunning = false;
        }
        if (m_CurrrentScene && m_CurrrentScene->HandleEvents() != 0) {
            spdlog::error("Scene event handling failed for event type {}", event.type);
            return -1;
        };
    }
    return 0;
};

int GameManager::Update() {
    return m_CurrrentScene ? m_CurrrentScene->Update() : 0;
};

int GameManager::Render() {
    auto& w = Context().windowCtx;
    auto* vg = Context().managerCtx.nvgContext;
    int width, height, pixelWidth, pixelHeight = 0;
    if (!SDL_GetWindowSize(w.window, &width, &height) ||
        !SDL_GetWindowSizeInPixels(w.window, &pixelWidth, &pixelHeight)) {
        spdlog::error("Window size query failed: {}", SDL_GetError());
        return -1;
    };
    if (width <= 0 || height <= 0 || pixelWidth <= 0 || pixelHeight <= 0) {
        spdlog::warn("Skipping render for non-positive window size {} x {} (pixels {} x {})",
            width, height, pixelWidth, pixelHeight);
        return 0;
    };
    if (m_lastLoggedWindowSize.x != width || m_lastLoggedWindowSize.y != height) {
        spdlog::debug("Window size changed to {} x {} (drawable {} x {})",
            width, height, pixelWidth, pixelHeight);
        m_lastLoggedWindowSize = glm::ivec2(width, height);
    };

    if (!SDL_SetRenderDrawColor(w.renderer, 255, 200, 221, 255) ||
        !SDL_RenderClear(w.renderer) ||
        (m_CurrrentScene && m_CurrrentScene->RenderSDL() != 0) ||
        !SDL_FlushRenderer(w.renderer)) {
        spdlog::error("SDL rendering failed: {}", SDL_GetError());
        return -1;
    }
    glViewport(0, 0, pixelWidth, pixelHeight);
    glClearStencil(0);
    glClear(GL_STENCIL_BUFFER_BIT);

    nvgBeginFrame(vg, width, height,
        static_cast<float>(pixelWidth) / width
    );
    const float scale = std::min(width / w.logicalSize.x, height / w.logicalSize.y);
    const glm::ivec2 offset = glm::ivec2(
        (width  - w.logicalSize.x * scale) * 0.5f,
        (height - w.logicalSize.y * scale) * 0.5f
    );
    nvgSave(vg);
    nvgScissor(vg, offset.x, offset.y,
        w.logicalSize.x * scale, w.logicalSize.y * scale
    );
    nvgTranslate(vg, offset.x, offset.y);
    nvgScale(vg, scale, scale);
    const int result = m_CurrrentScene ? m_CurrrentScene->Render() : 0;
    nvgRestore(vg);
    nvgEndFrame(vg);
    if (result != 0) {
        return result;
    };

    if (!SDL_RenderPresent(w.renderer)) {
        spdlog::error("SDL_RenderPresent failed: {}", SDL_GetError());
        return -1;
    }
    return 0;
};

int GameManager::Destroy() {
    if (m_CurrrentScene != nullptr) {
        m_CurrrentScene->Destroy();
        delete m_CurrrentScene;
        m_CurrrentScene = nullptr;
    } else {
        spdlog::warn("m_CurrentScene is already a nullptr, Destroy() called cancelled");
    };
    m_GameCtx.Destroy();
    TTF_Quit();
    SDL_Quit();
    spdlog::debug("Destroyed GameManager");
    return 0;
};


std::string GameManager::GetTimestamp() {
    using namespace std::chrono;
    auto now = system_clock::now();
    auto time = system_clock::to_time_t(now);
    auto ms = duration_cast<milliseconds>(
        now.time_since_epoch()
    ) % 1000;
    std::tm local{};
    localtime_r(&time, &local);
    std::ostringstream out;
    out << '['
        << std::put_time(&local, "%Y-%m-%d %H:%M:%S")
        << '.' << std::setfill('0') << std::setw(3) << ms.count()
        << ']';
    return out.str() + " ";
};

void GameManager::LoopDance() {
    m_LoopCtx.now = SDL_GetTicks();
    if (m_LoopCtx.now - m_LoopCtx.lastFrame >= static_cast<Uint64>(m_LoopCtx.danceTime)) {
        std::string letters(9, 'o');
        letters[m_LoopCtx.index] = 'O';
        std::cout << GetTimestamp()
                  << "[ "
                  << "\033[32minfo\033[0m"
                  << "]" 
                  << " main func is l"
                  << letters
                  << "p ......"
                  << std::flush;
        std::cout << '\r' << "\033[2K";
        m_LoopCtx.index = (m_LoopCtx.index + 1) % 9;
        m_LoopCtx.lastFrame = m_LoopCtx.now;
    }
};
