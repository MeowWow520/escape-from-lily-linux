// ------------------------------------------------------------
// src/core/Input.h
// Created by MeowWow520 on 2026-12-04
// ------------------------------------------------------------
#pragma once
#ifndef INPUT_H
#define INPUT_H

#include <spdlog/spdlog.h>

#include "Object.h"



class Input : public Object {
public:
    Input() = default;
    ~Input() override = default;

    int HandleKeyBoardEvent();
    int HandleMouseEvent();
    int HandleGameControllerEvent();

private:
    bool m_bIsLogMouseMotion{false};
    bool m_bIsLogMouseClick{true};
};

#endif // INPUT_H