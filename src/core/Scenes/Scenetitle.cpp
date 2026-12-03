// ------------------------------------------------------------
// src/core/Scenes/Scenetitle.cpp
// Created by MeowWow520 on 2026-11-29
// ------------------------------------------------------------
#include "Scenetitle.h"
#include <SDL3_ttf/SDL_ttf.h>



int Scenetitle::Initialize() {
    spdlog::debug("Initializing title scene");
    SetScenePrama(ScPrama::sceneName, "Scenetitle");
    SetScenePrama(ScPrama::worldScale, glm::vec2(3,3));
    SetScenePrama(ScPrama::worldSize, glm::vec2(3840,2560));
    spdlog::info(
        "{} worldScale be set as ({}, {})",
        GetScenePrama().sceneName,
        GetScenePrama().worldScale.x,
        GetScenePrama().worldScale.y
    );
    spdlog::info(
        "{} worldSize be set as ({}, {})",
        GetScenePrama().sceneName,
        GetScenePrama().worldSize.x,
        GetScenePrama().worldSize.y
    );

    m_EntityManager.AttachGameContext(Context());

    LOGGER(spdlog::level::info, 
        (m_EntityManager.Initialize() != 0),
        -1,
        "m_EntityManager.Initialize()"
    );

    Text::Prama prama = {
        .text = "Hello EntityManager!",
        .displayTime = 100.0f
    };
    LOGGER(spdlog::level::info,
        (m_EntityManager.Create<Text>(prama) == nullptr),
        -1,
        "m_EntityManager.Create<Text>"
    );

    // TEST
    TextPrama txp;
    txp.text = "MeowWow520";
    txp.displayTime = -1;
    txp.isOutOfDisplay = false;
    txp.fontPath = "assets/fonts/Noto_Sans_SC/static/NotoSansSC-Bold.ttf";
    txp.fontSize = 24;
    txp.ttfStype = TTF_STYLE_UNDERLINE;
    EntityPrama entityPrama{};
    entityPrama.renders.SDLColor = SDL_Color(0xff, 0x00, 0x54, 0xff);
    entityPrama.games.position.x = 0;
    entityPrama.games.position.y = 0;
    
    if (!m_EntityManager.Create<Text>(txp, entityPrama)) {
        return -1;
    }

    return 0;
};

int Scenetitle::HandleEvents(SDL_Event& event) {
    spdlog::trace("Title scene dispatching event type={}", event.type);
    for (const auto& entity : m_EntityManager.Entities()) {
        entity->HandleEvents(event);
    }
    return 0;
};

int Scenetitle::Update() {
    m_EntityManager.Update();
    for (const auto& entity : m_EntityManager.Entities()) {
        entity->Update();
    }
    return 0;
};

int Scenetitle::Render() {
    for (const auto& entity : m_EntityManager.Entities()) {
        if (entity->Render() != 0) {
            return -1;
        }
    }
    return 0;
};

int Scenetitle::Destroy() {
    return m_EntityManager.Destroy();
}
