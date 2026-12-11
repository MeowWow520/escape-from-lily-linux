// ------------------------------------------------------------
// src/core/Scenes/Scenetitle.cpp
// Created by MeowWow520 on 2026-11-29
// ------------------------------------------------------------
#include "Scenetitle.h"
#include <glm/ext/vector_float4.hpp>



int Scenetitle::Initialize() {
    spdlog::debug("Initializing title scene");
    SetScenePrama(ScPrama::sceneName, "Scenetitle");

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
        return -1;
    } else spdlog::debug("Input initialized successfully");

    // test
    ButtonPrama button_begin_game_prama{};
    button_begin_game_prama.buttonsize = glm::vec2{500,50};
    button_begin_game_prama.type = UIType::Button;
    button_begin_game_prama.backgrdColor = SDL_Color{0x60,0xa5,0xfa,0xff};
    button_begin_game_prama.onHoverColor = SDL_Color{0x25,0x63,0xeb,0xff};
    button_begin_game_prama.pressedColor = SDL_Color{0xff,0x6b,0xcb,0xff};
    // Modified by ChatGPT
    button_begin_game_prama.textPrama.text = "Begin Game";
    button_begin_game_prama.textPrama.fontSize = 24.0f;
    button_begin_game_prama.textPrama.fontPath =
        "assets/fonts/Noto_Sans_SC/static/NotoSansSC-Bold.ttf";
    button_begin_game_prama.entityPrama.games.position = glm::vec4{
        (Context().windowCtx.logicalSize.x/2) - 250,
        (Context().windowCtx.logicalSize.y/2) - 25,
        200,200};
    button_begin_game_prama.entityPrama.renders.isVisible = true;
    button_begin_game_prama.roundedRectrad = glm::vec4{25.0};
    if (!m_EntityManager.Create<Button>(button_begin_game_prama)) {
        spdlog::error("Failed to create title button");
        return -1;
    }


    TextPrama text_author_prama{};
    text_author_prama.text = "<--这是可爱的作者大人!";
    text_author_prama.fontSize = 25;
    text_author_prama.displayTime = -1;
    text_author_prama.entityPrama.renders.SDLColor = SDL_Color{0xff, 0x6b, 0xcb,0xff};
    text_author_prama.fontPath = "assets/fonts/Noto_Sans_SC/static/NotoSansSC-Bold.ttf";
    text_author_prama.entityPrama.games.position = glm::vec4{321, 321/2.5, 0, 0};
    if (!m_EntityManager.Create<Text>(text_author_prama)) {
        spdlog::error("Failed to create title text");
        return -1;
    }


    ImagePrama image_test{};
    image_test.imageFilePath = "assets/handers.jpg";
    image_test.entityPrama.games.position = glm::vec4{0,0,0,0};
    if (!m_EntityManager.Create<Image>(image_test)) {
        spdlog::error("Failed to create title image");
        return -1;
    }


    return 0;
};

int Scenetitle::HandleEvents() {
    if (m_Input.HandleGameControllerEvent() != 0 ||
        m_Input.HandleKeyBoardEvent()       != 0 ||
        m_Input.HandleMouseEvent()          != 0   ) {
        spdlog::error("Title scene input handling failed");
        return -1;
    }
    for (const auto& entity : m_EntityManager.Entities()) {
        if (entity->HandleEvents() != 0) {
            spdlog::error("Entity event handling failed, id={}",
                          entity->GetEntityPrama_Game_entityID());
            return -1;
        }
    }
    return 0;
};

int Scenetitle::Update() {
    if (m_EntityManager.Update() != 0) {
        spdlog::error("Title scene entity manager update failed");
        return -1;
    }
    for (const auto& entity : m_EntityManager.Entities()) {
        if (entity->Update() != 0) {
            spdlog::error("Entity update failed, id = {}",
                          entity->GetEntityPrama_Game_entityID());
            return -1;
        }
    }
    // test
    for (const auto& entity : m_EntityManager.Entities()) {
        if(entity->GetEntityPrama_Game_entityID() == 1) {
            
        }
    }
    
    return 0;
};

int Scenetitle::Render() {
    for (const auto& entity : m_EntityManager.Entities()) {
        if (dynamic_cast<Image*>(entity.get())) {
            continue;
        }
        if (entity->Render() != 0) {
            return -1;
        }
    }
    return 0;
};

int Scenetitle::RenderSDL() {
    for (const auto& entity : m_EntityManager.Entities()) {
        if (auto* image = dynamic_cast<Image*>(entity.get())) {
            if (image->Render() != 0) {
                return -1;
            }
        }
    }
    return 0;
}

int Scenetitle::Destroy() {
    return m_EntityManager.Destroy();
}
