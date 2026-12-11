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
    UIType m_type{UIType::Default};
    bool m_ableReactive{false};
    int m_layer{0};
    glm::vec4 m_paddingOut{0.0f};

public:
    using Prama = UIPrama;
    explicit UI(Prama uiPrama = {});
    ~UI() override = default;

    // Modified by ChatGPT
    SETGETTER(UIType, m_type);
    SETGETTER(AbleReactive, m_ableReactive);
    SETGETTER(Layer, m_layer);
    SETGETTER(PaddingOut, m_paddingOut);
};
#endif // UI_H
