// ------------------------------------------------------------
// src/core/Entities/Text.h
// Created by MeowWow520 on 2026-11-29
//
// Text class represents a text entity in the game.
// ------------------------------------------------------------
#pragma once
#ifndef TEXT_H
#define TEXT_H

#include <SDL3_ttf/SDL_ttf.h>
#include <string>

#include "BaseEntity.h"
#include "../Object.h"



struct TextPrama {
    bool centered{false}; // Position marks the center of the text image.
    int wrapWinth{0};
    float fontSize{50.0f};
    float displayTime{-1.0f};
    bool isOutOfDisplay{false};
    std::string text{"thereisnotext"};
    std::string fontPath{"/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"};
    TTF_FontStyleFlags ttfStype{TTF_STYLE_NORMAL};
    EntityPrama entityPrama{};
};

class Text : public BaseEntity {
public:
    using Prama = TextPrama;
    explicit Text(Prama textPrama = {});
    ~Text() override = default;

    int Initialize() override;
    int Render() override;
    int Update() override;
    int Destroy() override;
    bool IsDisplayTimeInf();
    bool SwitchFontStype();

private:
    TextPrama m_pTextPrama{};
    int m_image{0};
    glm::vec2 m_imageSize{0.0f};
    bool m_imageDirty{true};

    int RebuildImage();

public:
#define TEXT_SETGETTER(Name, Field)                       \
    const decltype(TextPrama::Field)& Get##Name() const { \
         return m_pTextPrama.Field; }                     \
    void Set##Name(decltype(TextPrama::Field) value) {    \
        m_pTextPrama.Field = std::move(value);            \
        m_imageDirty = true;                              \
    }

    TEXT_SETGETTER(Text, text)
    TEXT_SETGETTER(FontPath, fontPath)
    TEXT_SETGETTER(FontSize, fontSize)
    TEXT_SETGETTER(WrapWinth, wrapWinth)
    TEXT_SETGETTER(TTF_Stype, ttfStype)
#undef TEXT_SETGETTER

    SETGETTER(DisplayTime,    m_pTextPrama.displayTime);
    SETGETTER(IsOutOfDisplay, m_pTextPrama.isOutOfDisplay);

};
#endif // TEXT_H
