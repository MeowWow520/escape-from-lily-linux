// ------------------------------------------------------------
// src/core/Entities/UI/UI.cpp
// Created by MeowWow520 on 2026-12-05
// ------------------------------------------------------------
#include "UI.h"



// Modified by ChatGPT
UI::UI(Prama uiPrama)
    : BaseEntity(std::move(uiPrama.entityPrama)),
      m_type(uiPrama.type),
      m_ableReactive(uiPrama.ableReactive),
      m_layer(uiPrama.layer),
      m_paddingOut(uiPrama.paddingOut) {}
