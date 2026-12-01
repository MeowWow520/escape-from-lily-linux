// Created by MeowWow520 on 2026-11-29

#include "Text.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>



Text::Text(Prama prama)
    : m_pTextPrama(std::move(prama)) {
}

int Text::Initialize() {
    LOGGER(spdlog::level::info, 
        ((m_pTextPrama.ttfFont = 
            TTF_OpenFont(
            m_pTextPrama.fontPath.c_str(),
            m_pTextPrama.fontSize
            )) == nullptr),
        "m_pTextPrama.ttfFont.TTF_OpenFont"
    );
    m_pTextPrama.ttfText = TTF_CreateText(
        Context().managerCtx.ttfTextEngine,
        m_pTextPrama.ttfFont,
        m_pTextPrama.text.c_str(),
        m_pTextPrama.text.length()
    );
    if (m_pTextPrama.ttfText == nullptr) {
        spdlog::error("m_pTextPrama.ttfText.TTF_CreateText() failed: ttftext is a nullptr");
        TTF_CloseFont(m_pTextPrama.ttfFont);
        m_pTextPrama.ttfFont = nullptr;
        return -1;
    };
    auto& color = m_pTextPrama.entityPrama.renders.SDLColor;
    LOGGER(spdlog::level::info,
        !(TTF_SetTextColor(
            m_pTextPrama.ttfText,
            color.r, color.g, 
            color.b, color.a )),
        "TTF_SetTextColor()"
    );
    
    TTF_SetFontStyle(m_pTextPrama.ttfFont,m_pTextPrama.ttfStype);
    TTF_SetTextWrapWidth(m_pTextPrama.ttfText, m_pTextPrama.wrapWinth);
    return 0;
};

int Text::Update() {
    if ((m_pTextPrama.displayTime >= 0.0f &&
        !m_pTextPrama.isOutOfDisplay) || !IsDisplayTimeInf())
    {
        m_pTextPrama.displayTime -= Context().windowCtx.deltatime;
        if (m_pTextPrama.displayTime <= 0.0f) {
            m_pTextPrama.isOutOfDisplay = true;
            MarkAsBeDestory();
        }
    };
    float renderX = 0.0f;
    float renderY = 0.0f;
    float windowX = 0.0f;
    float windowY = 0.0f;
    
    SDL_GetMouseState(&windowX, &windowY);
    
    if (!SDL_RenderCoordinatesFromWindow(
        Context().windowCtx.renderer,
        windowX, windowY,
        &renderX, &renderY)
    ) spdlog::error("Mouse coordinate conversion failed: {}", SDL_GetError());

    auto& pos = m_pTextPrama.entityPrama.games.position;
    pos.x = renderX;
    pos.y = renderY;
    return 0;
};

int Text::Render() {
    if (!m_pTextPrama.isOutOfDisplay || !IsDisplayTimeInf()) {
        TTF_DrawRendererText(
            m_pTextPrama.ttfText,
            m_pTextPrama.entityPrama.games.position.x,
            m_pTextPrama.entityPrama.games.position.y
        );
    }
    return 0;
};

int Text::Destroy() {
    if (m_pTextPrama.ttfText != nullptr) {
        TTF_DestroyText(m_pTextPrama.ttfText);
        m_pTextPrama.ttfText = nullptr;
    }
    if (m_pTextPrama.ttfFont != nullptr) {
        TTF_CloseFont(m_pTextPrama.ttfFont);
        m_pTextPrama.ttfFont = nullptr;
    }
    return 0;
}

bool Text::IsDisplayTimeInf() {
    return m_pTextPrama.displayTime == -1 ? true : false;
};