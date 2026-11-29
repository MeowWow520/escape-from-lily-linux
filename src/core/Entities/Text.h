// Created by MeowWow520 on 2026-11-29

#pragma once
#ifndef TEXT_H
#define TEXT_H

#include <string>
#include "BaseEntity.h"
#include "../Object.h"



enum class TextStype : int {
    Static = 0,
    Blod,
    Colored,
    Ltalic,
    Strikethrough,
    Lined,

};
struct TextPrama {
    std::string text{"thereisnotext"};
    std::string fontPath{"thereisnopath"};
    TextStype stype{TextStype::Static};
    float fontSize{1.0f};
    float displayTime{-1.0f};
    bool isOutOfDisplay{false};
    RenderPrama renderPrama{};
};

class Text : public Object {
public:
    Text() = default;
    ~Text() = default;

    int Initialize() override;
    int HandleEvents(SDL_Event& event) override;
    int Render() override;
    int Update() override;
    int Destroy() override;
};
#endif // TEXT_H
