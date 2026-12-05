// ------------------------------------------------------------
// src/core/Scenes/Scenetitle.cpp
// Created by MeowWow520 on 2026-11-29
// ------------------------------------------------------------
#include "Scenetitle.h"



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

    if (m_EntityManager.Initialize() != 0) {
        spdlog::error("EntityManager initialization failed");
        return -1;
    } else {
        spdlog::debug("EntityManager initialized successfully");
    };

    m_Input.AttachGameContext(Context());
    if (m_Input.Initialize() != 0) {
        spdlog::error("Input initialization failed");
        Destroy();
        return -1;
    } else spdlog::debug("Input initialized successfully");

    // test
    ButtonPrama prama = {};
    prama.buttonsize = glm::vec2{240 / 3,100 / 3};
    prama.type = UIType::Button;
    prama.backgrdColor = SDL_Color{0x60,0xa5,0xfa,0xff};
    prama.onHoverColor = SDL_Color{0x25,0x63,0xeb,0xff};
    prama.pressedColor = SDL_Color{0xff,0x6b,0xcb,0xff};
    prama.entityPrama.games.position = glm::vec4{200,200,200,200};
    prama.entityPrama.renders.isVisible = true;
    prama.roundedRectrad = glm::vec4{50.0f / 3.0f};
    m_EntityManager.Create<Button>(prama);
    return 0;
};

int Scenetitle::HandleEvents() {
    m_Input.HandleGameControllerEvent();
    m_Input.HandleKeyBoardEvent();
    m_Input.HandleMouseEvent();
    for (const auto& entity : m_EntityManager.Entities()) {
        entity->HandleEvents();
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
