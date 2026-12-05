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
#include <utility>
#include <glm/ext/vector_float2.hpp>

#include "UI.h"



struct ButtonPrama : public UIPrama {
    ButtonPrama() {
        type = UIType::Button;
    }
    std::function<void()> onHover{nullptr};
    std::function<void()> onClick{nullptr};
    glm::vec4 textPadding{0.0f};
    glm::vec2 buttonsize{0.0f};
    SDL_Color backgrdColor{SDL_Color{0X00,0X00,0X00,0X00}};
    TextPrama textPrama{};
};

class Button : public UI {
public:
    using Prama = ButtonPrama;
    explicit Button(Prama buttonPrama = {}, EntityPrama entityPrama = {});
    ~Button() override = default;

    int Initialize() override;
    int HandleEvents() override;
    int Render() override;
    int Update() override;
    int Destroy() override;
    
private:
    std::function<void()> m_onHover{};
    std::function<void()> m_onClick{};
    ButtonPrama m_ButtonPrama{};

public:
    SETGETTER(OnHover, m_onHover);
    SETGETTER(OnClick, m_onClick);
    SETGETTER(TextPrama, m_ButtonPrama);
    SETGETTER(ButtonSize, m_ButtonPrama.buttonsize);
    SETGETTER(BackgrdColor, m_ButtonPrama.backgrdColor);
    glm::vec2 GetButtonCenter() const;
};
#endif // BUTTON_H