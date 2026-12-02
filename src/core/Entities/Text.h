// Created by MeowWow520 on 2026-11-29

#pragma once
#ifndef TEXT_H
#define TEXT_H

#include <SDL3_ttf/SDL_ttf.h>
#include <string>

#include "BaseEntity.h"
#include "../Object.h"



struct TextPrama {
    std::string text{"thereisnotext"};
    std::string fontPath{"/usr/share/fonts/truetype/noto/NotoSans-Bold.ttf"};
    float fontSize{50.0f};
    float displayTime{-1.0f};
    bool isOutOfDisplay{false};
    int wrapWinth{0};
    TTF_Font* ttfFont{nullptr};
    TTF_Text* ttfText{nullptr};
    TTF_FontStyleFlags ttfStype{TTF_STYLE_NORMAL};
};

class Text : public BaseEntity {
public:
    using Prama = TextPrama;
    explicit Text(Prama textPrama = {}, EntityPrama entityPrama = {});
    ~Text() override = default;

    int Initialize() override;
    int Render() override;
    int Update() override;
    int Destroy() override;
    bool IsDisplayTimeInf();
    bool SwitchFontStype();

private:
    TextPrama m_pTextPrama{};

public:
    SETGETTER(Text,           m_pTextPrama.text);
    SETGETTER(FontPath,       m_pTextPrama.fontPath);
    SETGETTER(FontSize,       m_pTextPrama.fontSize);
    SETGETTER(TTF_Font,       m_pTextPrama.ttfFont);
    SETGETTER(TTF_Text,       m_pTextPrama.ttfText);
    SETGETTER(WrapWinth,      m_pTextPrama.wrapWinth);
    SETGETTER(TTF_Stype,      m_pTextPrama.ttfStype);
    SETGETTER(DisplayTime,    m_pTextPrama.displayTime);
    SETGETTER(IsOutOfDisplay, m_pTextPrama.isOutOfDisplay);

};
#endif // TEXT_H
