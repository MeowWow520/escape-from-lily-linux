// Created by MeowWow520 on 2026-11-29

#include "Scenetitle.h"



int Scenetitle::Initialize() {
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
        "m_EntityManager.Initialize()"
    );

    Text::Prama prama = {
        .text = "Hello EntityManager!",
        .displayTime = 100.0f
    };
    LOGGER(spdlog::level::info,
        (m_EntityManager.Create<Text>(prama) == nullptr),
        "m_EntityManager.Create<Text>"
    );
    return 0;
};

int Scenetitle::HandleEvents(SDL_Event& event) {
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
        entity->Render();
    }
    return 0;
};

int Scenetitle::Destroy() {
    return m_EntityManager.Destroy();
}
