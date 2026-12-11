// ------------------------------------------------------------
// src/core/Entities/UI/Button.h
// Created by MeowWow520 on 2026-12-03
//
// Button class represents a button UI element in the game.
// ------------------------------------------------------------
#pragma once
#ifndef BUTTON_H
#define BUTTON_H

#include <nanovg.h>
#include <algorithm>
#include <utility>
#include <glm/ext/vector_float2.hpp>

#include "UI.h"



struct ButtonPrama : public UIPrama {
    bool isHovered{false};
    bool isPressed{false};
    glm::vec2 buttonsize{0.0f};
    glm::vec4 textPadding{0.0f};
    glm::vec4 roundedRectrad{0.0f};
    SDL_Color backgrdColor{SDL_Color{0X00,0X00,0X00,0X00}};
    SDL_Color onHoverColor{SDL_Color{0X00,0X00,0X00,0X00}};
    SDL_Color pressedColor{SDL_Color{0X00,0X00,0X00,0X00}};
    TextPrama textPrama{};
    ButtonPrama() {
        type = UIType::Button;
    }
};

class Button : public UI {
public:
    using Prama = ButtonPrama;
    explicit Button(Prama buttonPrama = {});
    ~Button() override = default;

    int DrawButton();
    bool IsContains(const glm::vec2& point);
    bool IsClicked();
    glm::vec2 GetButtonCenter();


    int Initialize() override;
    int HandleEvents() override;
    int Render() override;
    int Update() override;
    int Destroy() override;

private:
    bool ContainsWindowPoint(const glm::vec2& point);
    bool m_isHovered{false};
    bool m_isPressed{false};
    glm::vec2 m_buttonSize{0.0f};
    glm::vec4 m_textPadding{0.0f};
    glm::vec4 m_roundedRectRad{0.0f};
    SDL_Color m_backgrdColor{0, 0, 0, 0};
    SDL_Color m_onHoverColor{0, 0, 0, 0};
    SDL_Color m_pressedColor{0, 0, 0, 0};
    std::string m_text;
    TTF_FontStyleFlags m_textStyle{TTF_STYLE_NORMAL};

public:
    // Modified by ChatGPT
    SETGETTER(IsHovered, m_isHovered);
    SETGETTER(IsPressed, m_isPressed);
    SETGETTER(ButtonSize, m_buttonSize);
    SETGETTER(BackgrdColor, m_backgrdColor);
    SETGETTER(OnHoverColor, m_onHoverColor);
    SETGETTER(PressedColor, m_pressedColor);
    SETGETTER(RoundedRectRad, m_roundedRectRad);
};
#endif // BUTTON_H
