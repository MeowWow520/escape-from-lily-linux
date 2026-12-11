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
    // Modified by ChatGPT
    ButtonPrama() {
        type = UIType::Button;
        textPrama.text.clear();
        textPrama.entityPrama.renders.SDLColor = SDL_Color{255, 255, 255, 255};
    }
};

// Modified by ChatGPT
struct ButtonState {
    bool isHovered{false};
    bool isPressed{false};
    glm::vec2 size{0.0f};
    glm::vec4 textPadding{0.0f};
    glm::vec4 roundedRectRad{0.0f};
    SDL_Color backgrdColor{0, 0, 0, 0};
    SDL_Color onHoverColor{0, 0, 0, 0};
    SDL_Color pressedColor{0, 0, 0, 0};
    SDL_Color textColor{255, 255, 255, 255};
    std::string text;
    std::string fontPath;
    float fontSize{50.0f};
    TTF_FontStyleFlags textStyle{TTF_STYLE_NORMAL};
    int fontId{-1};
};

class Button : public UI {
public:
    using Prama = ButtonPrama;
    explicit Button(Prama buttonPrama = {});
    ~Button() override = default;

    int DrawButton();
    int DrawButtonText();
    const std::string& GetText() const;
    void SetText(std::string text);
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
    ButtonState m_state{};

public:
    // Modified by ChatGPT
    SETGETTER(IsHovered, m_state.isHovered);
    SETGETTER(IsPressed, m_state.isPressed);
    SETGETTER(ButtonSize, m_state.size);
    SETGETTER(BackgrdColor, m_state.backgrdColor);
    SETGETTER(OnHoverColor, m_state.onHoverColor);
    SETGETTER(PressedColor, m_state.pressedColor);
    SETGETTER(RoundedRectRad, m_state.roundedRectRad);
};
#endif // BUTTON_H
