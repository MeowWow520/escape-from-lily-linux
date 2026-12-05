// ------------------------------------------------------------
// src/core/Scenes/Scenetitle.h
// Created by MeowWow520 on 2026-11-30
//
// Scenetitle class represents the title scene of the game.
// ------------------------------------------------------------
#pragma once
#ifndef SCENETITLE_H
#define SCENETITLE_H

#include <spdlog/spdlog.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <glm/detail/qualifier.hpp>

#include "Scene.h"
#include "../Input.h"
#include "../Entities/Text.h"
#include "../Entities/UI/Button.h"
#include "../EntityManager.h"



class Scenetitle : public Scene {
public:
    Scenetitle() = default;
    ~Scenetitle() = default;

    int Initialize() override;
    int HandleEvents() override;
    int Render() override;
    int Update() override;
    int Destroy() override;
protected:

private:
    EntityManager m_EntityManager{};
    Input m_Input{};
    Button* m_clickButton{nullptr};
    Text* m_counterText{nullptr};
    Uint64 m_clickCount{0};
};
#endif // SCENETITLE_H
