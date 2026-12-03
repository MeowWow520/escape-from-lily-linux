// ------------------------------------------------------------
// src/core/Logger.h
// Created by MeowWow520 on 2026-11-27
//
// ChatGPT-6.2-Astra Medium assist this file on 2026-12-03
// Some Logger Added By ChatGPT-6.2-Astra Medium
// ------------------------------------------------------------
#pragma once
#ifndef LOGGER_H
#define LOGGER_H

#include <spdlog/spdlog.h>
#include <utility>



namespace efl {

inline void LogSuccess(spdlog::level::level_enum, const char* operation) {
    spdlog::debug("{} Called Successful", operation);
}

template <typename... Args>
void LogSuccess(spdlog::level::level_enum level,
                spdlog::format_string_t<Args...> format,
                Args&&... args) {
    spdlog::log(level, format, std::forward<Args>(args)...);
}

} // namespace efl

#define LOGGER(lvl, flags, failure_return, msg, ...)             \
    do {                                                         \
        if (flags) {                                             \
            spdlog::error("{} failed: {}", msg, SDL_GetError()); \
            return failure_return;                               \
        }                                                        \
        efl::LogSuccess(lvl, msg __VA_OPT__(, ) __VA_ARGS__);    \
    } while (false)

#endif // LOGGER_H
