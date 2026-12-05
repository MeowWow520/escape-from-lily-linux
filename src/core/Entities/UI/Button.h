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
    bool ContainsWindowPoint(glm::vec2 point);
    bool m_clicked{false};
    ButtonPrama m_ButtonPrama{};

public:
    SETGETTER(IsHovered, m_ButtonPrama.isHovered);
    SETGETTER(IsPressed, m_ButtonPrama.isPressed);
    SETGETTER(ButtonPrama, m_ButtonPrama);
    SETGETTER(ButtonSize, m_ButtonPrama.buttonsize);
    SETGETTER(BackgrdColor, m_ButtonPrama.backgrdColor);
    SETGETTER(OnHoverColor, m_ButtonPrama.onHoverColor);
    SETGETTER(PressedColor, m_ButtonPrama.pressedColor);
    SETGETTER(RoundedRectRad, m_ButtonPrama.roundedRectrad);
};
#endif // BUTTON_H