// Created by MeowWow520 on 2026-11-29

#include "Text.h"



Text::Text(TextParams params)
    : BaseEntity(std::move(params.entity)),
      m_pTextPrama(std::move(params.text)) {
}

int Text::Initialize() {
    m_pTextPrama.ttfFont = TTF_OpenFont(
        m_pTextPrama.fontPath.c_str(),
        m_pTextPrama.fontSize
    );
    if (m_pTextPrama.ttfFont == nullptr) {
        return -1;
    }

    m_pTextPrama.ttfText = TTF_CreateText(
        Context().managerCtx.ttfTextEngine,
        m_pTextPrama.ttfFont,
        m_pTextPrama.text.c_str(),
        m_pTextPrama.text.length()
    );
    if (m_pTextPrama.ttfText == nullptr) {
        TTF_CloseFont(m_pTextPrama.ttfFont);
        m_pTextPrama.ttfFont = nullptr;
        return -1;
    }

    TTF_SetTextColor(m_pTextPrama.ttfText, 0x72, 0xdd, 0xf7, 0xFF);
    m_pTextPrama.isOutOfDisplay = false;
    return 0;
};

int Text::HandleEvents(SDL_Event& event) {
    (void)event;
    return 0;
};

int Text::Update() {
    if (m_pTextPrama.displayTime >= 0.0f &&
        !m_pTextPrama.isOutOfDisplay) {
        m_pTextPrama.displayTime -= Context().windowCtx.deltatime;
        if (m_pTextPrama.displayTime <= 0.0f) {
            m_pTextPrama.isOutOfDisplay = true;
            MarkAsBeDestory();
        }
    };
    return 0;
};

int Text::Render() {
    if (!m_pTextPrama.isOutOfDisplay) {
        TTF_DrawRendererText(m_pTextPrama.ttfText, 0, 0);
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
