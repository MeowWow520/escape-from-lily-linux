// ------------------------------------------------------------
// src/main.cpp
// Created by MeowWow520 on 2026-11-25
// 
// Main entry point for the Escape from Lily game.
// ------------------------------------------------------------
#include "core/Logger.h"
#include "core/GameManager.h"



int main() {
    spdlog::set_level(spdlog::level::debug);
    
    GameManager gameManager;

    LOGGER(spdlog::level::info,
        gameManager.Initialize(),
        -1,
        "GameManager Initialize()"
    );
    
    return gameManager.Running();
}
