// ------------------------------------------------------------
// src/core/Entities/BaseEntity.h
// Created by MeowWow520 on 2026-11-25
// 
// BaseEntity class represents a base entity in the game.
// ------------------------------------------------------------
#pragma once
#ifndef BASEENTITY_H
#define BASEENTITY_H

#include <cmath>
#include <string>
#include <utility>
#include <cinttypes>
#include <SDL3/SDL.h>
#include <glm/glm.hpp>

#include "../Object.h"



struct RenderPrama {
    bool isTextureDirty{false};
    bool isVisible{false};
    bool isMirror{false};
    glm::vec3 rotation{0.0f,0.0f,0.0f}; // Define in 360
    // Hitbox .xy = box wigth and height, center is point(0, 0)
    glm::vec2 hitbox{0.0f,0.0f};
    glm::vec2 originalSize{0.0f,0.0f};
    glm::vec2 textureSize{0.0f,0.0f};
    // Scale .xy = scale center, .wh = scale level in diff
    glm::vec4 scale{1.0f,1.0f,0.5f,0.5f};
    SDL_Texture* SDLTexture{nullptr};
    SDL_Color SDLColor{0x00,0x00,0x00,0x00};
    SDL_BlendMode SDLBlendMode{SDL_BLENDMODE_BLEND};
    std::string texturePath{"./assets"};
};

struct EntityGame {
    Uint64 entityID{0};
    float health{0.0f};
    float currentSpeed{0.0f};
    glm::vec2 direction{0.0f,0.0f};
    glm::vec4 position{0.0f,0.0f,0.0f,0.0f};
    std::string name{"thereisnoname"};
    bool shouldBeDestory{false};
    bool isPublicEntity{false};
};

struct EntityPrama {
    RenderPrama renders{};
    EntityGame games{};
};

class BaseEntity : public Object {
public:
    explicit BaseEntity(EntityPrama prama = {})
        : m_pEntityPrama(std::move(prama)) {}

    ~BaseEntity() override = default;
    const EntityPrama& GetEntityPrama() const {
        return m_pEntityPrama;
    }
    
private:
    EntityPrama m_pEntityPrama{};

public:
// funny macros children ~
#define SETGETTER(Name, Member)                 \
    const decltype(Member)& Get##Name() const { \
        return Member;                          \
    }                                           \
    void Set##Name(decltype(Member) value) {    \
        Member = std::move(value);              \
    }

#define RENDER_SETGETTER(Field) \
    SETGETTER(EntityPrama_Render_##Field, m_pEntityPrama.renders.Field)
#define   GAME_SETGETTER(Field) \
    SETGETTER(EntityPrama_Game_##Field, m_pEntityPrama.games.Field)

    RENDER_SETGETTER(isTextureDirty)
    RENDER_SETGETTER(isVisible)
    RENDER_SETGETTER(isMirror)
    RENDER_SETGETTER(rotation)
    RENDER_SETGETTER(hitbox)
    RENDER_SETGETTER(originalSize)
    RENDER_SETGETTER(scale)
    RENDER_SETGETTER(SDLColor)
    RENDER_SETGETTER(SDLTexture)
    RENDER_SETGETTER(SDLBlendMode)
    RENDER_SETGETTER(texturePath)
    RENDER_SETGETTER(textureSize)

    GAME_SETGETTER(health)
    GAME_SETGETTER(currentSpeed)
    GAME_SETGETTER(direction)
    GAME_SETGETTER(position)
    GAME_SETGETTER(name)
    GAME_SETGETTER(entityID)
    GAME_SETGETTER(shouldBeDestory)
    GAME_SETGETTER(isPublicEntity)

#undef GAME_SETGETTER
#undef RENDER_SETGETTER
};
#endif // BASEENTITY_H
