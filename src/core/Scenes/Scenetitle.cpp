// ------------------------------------------------------------
// src/core/Scenes/Scenetitle.cpp
// Created by MeowWow520 on 2026-11-29
// ------------------------------------------------------------
#include "Scenetitle.h"



namespace {
std::string ClickCountText(Uint64 count) {
    return "You have clicked " + std::to_string(count) + (count == 1 ? " time" : " times");
}
}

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

    const auto size = Context().windowCtx.logicalSize;
    TextPrama counter{};
    counter.centered = true;
    counter.fontSize = 36.0f;
    counter.entityPrama.games.position = {size.x * 0.5f, size.y * 0.34f, 0, 0};
    counter.entityPrama.renders.SDLColor = {46, 30, 50, 255};
    counter.entityPrama.renders.isVisible = true;
    m_clickCount = 0;
    counter.text = ClickCountText(m_clickCount);
    m_counterText = m_EntityManager.Create<Text>(counter);
    if (!m_counterText)
        return -1;

    ButtonPrama button{};
    button.ableReactive = true;
    button.buttonsize = {180, 56};
    const glm::vec2 center{size.x * 0.5f, size.y * 0.5f};
    button.entityPrama.games.position = glm::vec4(center - button.buttonsize * 0.5f, 0, 0);
    button.entityPrama.renders.isVisible = true;
    button.backgrdColor = {41, 76, 150, 255};
    button.onHoverColor = {49, 90, 177, 255};
    button.pressedColor = {32, 53, 105, 255};
    button.roundedRectrad = glm::vec4(14.0f);
    m_clickButton = m_EntityManager.Create<Button>(button);
    if (!m_clickButton)
        return -1;

    TextPrama label = counter;
    label.text = "Click";
    label.fontSize = 24.0f;
    label.entityPrama.games.position = glm::vec4(center, 0, 0);
    label.entityPrama.renders.SDLColor = {255, 255, 255, 255};
    if (!m_EntityManager.Create<Text>(label))
        return -1;
    return 0;
};

int Scenetitle::HandleEvents() {
    m_Input.HandleGameControllerEvent();
    m_Input.HandleKeyBoardEvent();
    m_Input.HandleMouseEvent();
    for (const auto& entity : m_EntityManager.Entities()) {
        entity->HandleEvents();
    }
    if (m_clickButton->IsClicked()) {
        ++m_clickCount;
        m_counterText->SetText(ClickCountText(m_clickCount));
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
