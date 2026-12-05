// ------------------------------------------------------------
// src/core/Entities/UI/UI.h
// Created by MeowWow520 on 2026-12-02
// 
// UI class represents a user interface element in the game.
// ------------------------------------------------------------
#pragma once
#ifndef UI_H
#define UI_H

#include <functional>
#include <utility>

#include "../BaseEntity.h"
#include "../Text.h"



enum class UIType {
    Button,
    Default,
    Slider,
    Checkbox,
    Label,
    TextInput,
    Dropdown,
    ProgressBar,
    Image,
    Panel,
    Tooltip
};
struct UIPrama {
    bool ableReactive{false};
    int layer{0};
    glm::vec4 paddingOut{0.0f};
    UIType type{UIType::Default};
    EntityPrama entityPrama{};
};

class UI : public BaseEntity {
private:
    UIPrama m_pUIPrama{};

public:
    using Prama = UIPrama;
    explicit UI(Prama uiPrama = {});
    ~UI() override = default;

    SETGETTER(UIType, m_pUIPrama.type);
    SETGETTER(AbleReactive, m_pUIPrama.ableReactive);
    SETGETTER(Layer, m_pUIPrama.layer);
    SETGETTER(PaddingOut, m_pUIPrama.paddingOut);
};
#endif // UI_H
