// ------------------------------------------------------------
// src/core/GameCtx.cpp
// Created by MeowWow520 on 2026-11-27
// ------------------------------------------------------------
#define NANOVG_GL3_IMPLEMENTATION
#define GL_GLEXT_PROTOTYPES

#include <SDL3/SDL_opengl.h>
#include <nanovg.h>
#include <nanovg_gl.h>

#include "GameCtx.h"



int GameCtx::Initialize() {
    auto& w = m_GameContext.windowCtx;
    w.FPS = 60.0f;
    spdlog::info("FPS be set as 60.0f");
    w.isRunning = false;
    w.logicalSize = glm::vec2(800, 600);
    w.title = "Escape from Lily";
    spdlog::debug("Preparing window title = '{}' logical_size = {} x {} fps = {}",
        w.title, w.logicalSize.x, w.logicalSize.y, w.FPS);

    if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3) ||
        !SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 2) ||
        !SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE) ||
        !SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8) ||
        !SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1)) {
        spdlog::error("OpenGL 3.2 core attributes failed: {}", SDL_GetError());
        return -1;
    }

    w.window = SDL_CreateWindow(w.title, 800, 600,
        SDL_WINDOW_OPENGL |
        SDL_WINDOW_RESIZABLE |
        SDL_WINDOW_HIGH_PIXEL_DENSITY
    );
    if (!w.window) {
        spdlog::error("SDL_CreateWindow failed: {}", SDL_GetError());
        return -1;
    }
    spdlog::debug("SDL window created flags = OPENGL | RESIZABLE | HIGH_PIXEL_DENSITY");

    w.glContext = SDL_GL_CreateContext(w.window);
    if (!w.glContext || !SDL_GL_MakeCurrent(w.window, w.glContext)) {
        spdlog::error("OpenGL context failed: {}", SDL_GetError());
        Destroy();
        return -1;
    }
    spdlog::debug("OpenGL 3.2 core context created and made current");

    m_GameContext.managerCtx.nvgContext =
        nvgCreateGL3(NVG_ANTIALIAS | NVG_STENCIL_STROKES);
    if (!m_GameContext.managerCtx.nvgContext) {
        spdlog::error("NanoVG GL3 context creation failed");
        Destroy();
        return -1;
    }
    spdlog::debug("NanoVG GL3 initialized with antialiasing and stencil strokes");

    w.lastFrameTime = SDL_GetPerformanceCounter();
    w.isRunning = true;
    spdlog::info("Graphics context ready for {} ({}x{})", w.title,
        w.logicalSize.x, w.logicalSize.y);
    return 0;
};

int GameCtx::Destroy() {
    auto& w = m_GameContext.windowCtx;
    auto& vg = m_GameContext.managerCtx.nvgContext;
    w.isRunning = false;
    if (vg) {
        SDL_GL_MakeCurrent(w.window, w.glContext);
        nvgDeleteGL3(vg);
        vg = nullptr;
        spdlog::debug("NanoVG context destroyed");
    }
    if (w.glContext) {
        SDL_GL_DestroyContext(w.glContext);
        w.glContext = nullptr;
        spdlog::debug("OpenGL context destroyed");
    }
    if (w.window) {
        SDL_DestroyWindow(w.window);
        w.window = nullptr;
        spdlog::debug("SDL window destroyed");
    }
    spdlog::debug("Destroyed NanoVG, OpenGL context and window");
    spdlog::debug("Game context destroyed");
    return 0;
};

void GameCtx::BeginFrame() {
    auto& w = m_GameContext.windowCtx;

    const Uint64 now = SDL_GetPerformanceCounter();
    const float dt = static_cast<float>(now - w.lastFrameTime) /
                     static_cast<float>(SDL_GetPerformanceFrequency());

    w.deltatime = std::min(dt, 0.1f);
    w.lastFrameTime = now;
};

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
};
