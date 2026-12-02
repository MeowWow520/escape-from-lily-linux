// Created by MeowWow520 on 2026-11-26

#include "GameManager.h"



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
    m_LoopCtx.lastFrame = SDL_GetTicks();
    while (Context().windowCtx.isRunning) {
        m_GameCtx.BeginFrame();
        LoopDance();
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