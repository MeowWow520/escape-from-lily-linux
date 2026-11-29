// Created by MeowWow520 on 2026-11-27

#pragma once
#ifndef LOGGER_H
#define LOGGER_H

#include <spdlog/spdlog.h>



#define LOGGER(lvl, flags, msg)                              \
    if (flags) {                                             \
        spdlog::error("{} failed: {}", msg, SDL_GetError()); \
        return -1; }                                         \
    spdlog::log(lvl, "{} Called Successful", msg);           \


#endif // LOGGER_H