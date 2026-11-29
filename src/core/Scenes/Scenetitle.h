// Created by MeowWow520 on 2026-11-29

#pragma once
#ifndef SCENETITLE_H
#define SCENETITLE_H

#include "Scene.h"
#include <glm/detail/qualifier.hpp>
#include <spdlog/spdlog.h>
#include "../Entities/Text.h"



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
    Text* txt{};
};
#endif // SCENETITLE_H