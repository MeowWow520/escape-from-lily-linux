// ------------------------------------------------------------
// src/core/Entities/UI/Button.cpp
// Created by MeowWow520 on 2026-12-04
// ------------------------------------------------------------
#include "Button.h"


Button::Button(Prama buttonPrama, EntityPrama entityPrama)
    : UI(buttonPrama, std::move(entityPrama)),
      m_ButtonPrama(std::move(buttonPrama)) {}


int Button::Initialize() {
    spdlog::debug("Initializing Button entity id = {} text = '{}' style = {}",
        GetEntityPrama_Game_entityID(),
        GetTextPrama().textPrama.text,
        GetTextPrama().textPrama.ttfStype
    );
    return 0;
};

int Button::HandleEvents() {

    return 0;
};

int Button::Render() {
    auto* vgctx = Context().managerCtx.nvgContext;

    nvgBeginPath(vgctx);
    nvgRect(vgctx,
        GetEntityPrama_Game_position().x, 
        GetEntityPrama_Game_position().y,
        GetButtonSize().x,
        GetButtonSize().y
    );
    NVGcolor backgrdColor = {
        GetBackgrdColor().r / 255.0f,
        GetBackgrdColor().g / 255.0f,
        GetBackgrdColor().b / 255.0f,
        GetBackgrdColor().a / 255.0f
    };
    nvgFillColor(vgctx,backgrdColor);
    nvgFill(vgctx);
    return 0;
};

int Button::Update() {
    return 0;
};

int Button::Destroy() {
    return 0;
};

