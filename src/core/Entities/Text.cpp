// Created by MeowWow520 on 2026-11-29

#include "Text.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <spdlog/common.h>
#include <spdlog/spdlog.h>



Text::Text(Prama textPrama, EntityPrama entityPrama)
    : BaseEntity(std::move(entityPrama)), m_pTextPrama(std::move(textPrama)) {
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
    const auto& color = GetEntityPrama().renders.SDLColor;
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
            SetEntityPrama_Game_shouldBeDestory(true);
        }
    };
    return 0;
};

int Text::Render() {
    if (!m_pTextPrama.isOutOfDisplay || !IsDisplayTimeInf()) {
        TTF_DrawRendererText(
            m_pTextPrama.ttfText,
            GetEntityPrama().games.position.x,
            GetEntityPrama().games.position.y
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