// ------------------------------------------------------------
// src/core/GameManager.cpp
// Created by MeowWow520 on 2026-11-26
// ------------------------------------------------------------
#include <SDL3/SDL_opengl.h>
#include <nanovg.h>
#include <algorithm>

#include "GameManager.h"



int GameManager::Initialize() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        spdlog::error("Failed to initialize SDL: {}", SDL_GetError());
        return -1;
    }
    if (!TTF_Init()) {
        spdlog::error("Failed to initialize TTF: {}", SDL_GetError());
        return -1;
    }

    if (m_GameCtx.Initialize() != 0) {
        spdlog::error("Game context initialization failed");
        Destroy();
        return -1;
    }
    AttachGameContext(m_GameCtx.GetGameContext());
    spdlog::debug("GameManager attached to shared game context");

    m_CurrrentScene = new Scenetitle();
    m_CurrrentScene->AttachGameContext(Context());
    if (m_CurrrentScene->Initialize() != 0) {
        spdlog::error("Scene initialization failed");
        Destroy();
        return -1;
    }
    spdlog::info("Current scene: {}", m_CurrrentScene->GetScenePrama().sceneName);

    return 0;
};

int GameManager::Running() {
    SDL_Event event;
    m_LoopCtx.lastFrame = SDL_GetTicks();
    while (Context().windowCtx.isRunning) {
        m_GameCtx.BeginFrame();
        LoopDance();
        HandleEvents(event);
        if (Update() != 0 || Render() != 0) {
            Destroy();
            return -1;
        }
        m_GameCtx.EndFrame();
    }
    Destroy();
    return 0;
};

int GameManager::HandleEvents(SDL_Event& event) {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            // doing something with mouse motion events
        } else if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ||
                   event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
            spdlog::debug("Mouse button {} {} at ({:.1f}, {:.1f})",
                event.button.button,
                event.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? "pressed" : "released",
                event.button.x, event.button.y);
        }
        if (event.type == SDL_EVENT_QUIT) {
            spdlog::info("Window close event received");
            Context().windowCtx.isRunning = false;
        }
        if (m_CurrrentScene && m_CurrrentScene->HandleEvents(event) != 0) {
            spdlog::error("Scene event handling failed for event type {}", event.type);
            return -1;
        }
    }
    return 0;
};

int GameManager::Update() {
    return m_CurrrentScene ? m_CurrrentScene->Update() : 0;
};

int GameManager::Render() {
    auto& w = Context().windowCtx;
    auto* vg = Context().managerCtx.nvgContext;
    int width = 0;
    int height = 0;
    int pixelWidth = 0;
    int pixelHeight = 0;
    if (!SDL_GetWindowSize(w.window, &width, &height) ||
        !SDL_GetWindowSizeInPixels(w.window, &pixelWidth, &pixelHeight)) {
        spdlog::error("Window size query failed: {}", SDL_GetError());
        return -1;
    }
    if (width <= 0 || height <= 0 || pixelWidth <= 0 || pixelHeight <= 0) {
        spdlog::warn("Skipping render for non-positive window size {}x{} (pixels {}x{})",
            width, height, pixelWidth, pixelHeight);
        return 0;
    }
    if (m_lastLoggedWindowSize.x != width || m_lastLoggedWindowSize.y != height) {
        spdlog::debug("Window size changed to {}x{} (drawable {}x{})",
            width, height, pixelWidth, pixelHeight);
        m_lastLoggedWindowSize = glm::ivec2(width, height);
    }

    glViewport(0, 0, pixelWidth, pixelHeight);
    glClearColor(1.0f, 200.0f / 255.0f, 221.0f / 255.0f, 1.0f);
    glClearStencil(0);
    glClear(GL_COLOR_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

    const float pixelRatio = static_cast<float>(pixelWidth) / width;
    nvgBeginFrame(vg, width, height, pixelRatio);
    const float scale = std::min(width / w.logicalSize.x, height / w.logicalSize.y);
    const float offsetX = (width - w.logicalSize.x * scale) * 0.5f;
    const float offsetY = (height - w.logicalSize.y * scale) * 0.5f;
    nvgSave(vg);
    nvgScissor(vg, offsetX, offsetY, w.logicalSize.x * scale, w.logicalSize.y * scale);
    nvgTranslate(vg, offsetX, offsetY);
    nvgScale(vg, scale, scale);
    const int result = m_CurrrentScene ? m_CurrrentScene->Render() : 0;
    nvgRestore(vg);
    nvgEndFrame(vg);
    if (result != 0) {
        return result;
    }

    if (!SDL_GL_SwapWindow(w.window)) {
        spdlog::error("SDL_GL_SwapWindow failed: {}", SDL_GetError());
        return -1;
    }
    return 0;
};

int GameManager::Destroy() {
    spdlog::debug("Shutting down GameManager");
    if (m_CurrrentScene != nullptr) {
        m_CurrrentScene->Destroy();
        delete m_CurrrentScene;
        m_CurrrentScene = nullptr;
    }
    m_GameCtx.Destroy();
    TTF_Quit();
    SDL_Quit();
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
                  << "["
                  << "\033[32minfo\033[0m"
                  << "]" 
                  << " Entering main l"
                  << letters
                  << "p ......"
                  << std::flush;
        std::cout << '\r' << "\033[2K";
        m_LoopCtx.index = (m_LoopCtx.index + 1) % 9;
        m_LoopCtx.lastFrame = m_LoopCtx.now;
    }
};
