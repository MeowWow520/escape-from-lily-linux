// Created by MeowWow520 on 2026-12-02

#pragma once
#ifndef UI_H
#define UI_H

#include <functional>

#include "BaseEntity.h"
#include "Text.h"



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
    glm::vec4 padding{0.0f};
    UIType type{UIType::Default};
};

class UI : public BaseEntity {
private:
    UIPrama m_pUIPrama{};

public:
    using Prama = UIPrama;
    explicit UI(Prama uiPrama = {}, EntityPrama entityPrama = {});
    ~UI() override = default;

    int Initialize() override;
    int Render() override;
    int Update() override;
    int Destroy() override;

    SETGETTER(UIType, m_pUIPrama.type);
    SETGETTER(AbleReactive, m_pUIPrama.ableReactive);
    SETGETTER(Layer, m_pUIPrama.layer);
    SETGETTER(Padding, m_pUIPrama.padding);
};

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
#endif // UI_H
