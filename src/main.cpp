// ------------------------------------------------------------
// src/main.cpp
// Created by MeowWow520 on 2026-11-25
// 
// Main entry point for the Escape from Lily game.
// ------------------------------------------------------------
#include <spdlog/common.h>
#include <spdlog/spdlog.h>
#include "core/GameManager.h"



int main() {
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%5l%$] %v");
    spdlog::info("Setting up logging level to debug and setting log pattern");
    spdlog::set_level(spdlog::level::debug);
    
    GameManager gameManager;

    if (gameManager.Initialize() != 0) {
        spdlog::error("GameManager initialization failed");
        return -1;
    }
    return gameManager.Running();
}
