// ------------------------------------------------------------
// src/core/Entities/UI/UI.cpp
// Created by MeowWow520 on 2026-12-05
// ------------------------------------------------------------
#include "UI.h"



UI::UI(Prama uiPrama)
    : BaseEntity(std::move(uiPrama.entityPrama)),
      m_pUIPrama(std::move(uiPrama)) {}