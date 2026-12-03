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

#include "UI.h"



struct ButtonPrama : public UIPrama {
    ButtonPrama() {
        type = UIType::Button;
    }
    std::function<void()> onHover{nullptr}; 
    std::function<void()> onClick{nullptr};
    TextPrama textPrama{};
};

class Button : public UI {
public:
    using Prama = ButtonPrama;
    explicit Button(Prama buttonPrama = {}, EntityPrama entityPrama = {});
    ~Button() override = default;

    int Initialize() override;
    int Render() override;
    int Update() override;
    int Destroy() override;

private:
    std::function<void()> m_onHover{};
    std::function<void()> m_onClick{};
    TextPrama m_textPrama{};
};
#endif // BUTTON_H