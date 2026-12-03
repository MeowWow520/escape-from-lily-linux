// ------------------------------------------------------------
// src/core/Scenes/Scenetitle.h
// Created by MeowWow520 on 2026-11-30
//
// Scenetitle class represents the title scene of the game.
// ------------------------------------------------------------
#pragma once
#ifndef SCENETITLE_H
#define SCENETITLE_H

#include <glm/detail/qualifier.hpp>
#include <spdlog/common.h>

#include "../Logger.h"
#include "Scene.h"
#include "../Entities/Text.h"
#include "../EntityManager.h"



class Scenetitle : public Scene {
public:
    Scenetitle() = default;
    ~Scenetitle() = default;

    int Initialize() override;
    int HandleEvents(SDL_Event& event) override;
    int Render() override;
    int Update() override;
    int Destroy() override;
protected:

private:
    EntityManager m_EntityManager{};
};
#endif // SCENETITLE_H
