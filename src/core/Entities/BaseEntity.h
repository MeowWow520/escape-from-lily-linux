// Created by meowwow520 on 2026-11-25       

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
    // Scale .xy = scale center, .wh = scale level in diff
    glm::vec4 scale{1.0f,1.0f,0.5f,0.5f};
    SDL_Texture* SDLTexture{nullptr};
    SDL_Color SDLColor{0x00,0x00,0x00,0x00};
    SDL_BlendMode SDLBlendMode{SDL_BLENDMODE_BLEND};
    std::string texturePath{"./assets"};
};

struct EntityGame {
    float health{0.0f};
    float currentSpeed{0.0f};
    glm::vec2 direction{0.0f,0.0f};
    glm::vec4 position{0.0f,0.0f,0.0f,0.0f};
    std::string name{"thereisnoname"};
};

struct EntityPrama {
    RenderPrama Renders{};
    EntityGame Games{};
};

struct LiftTime {
    bool shouldBeDestory{false};
    bool isPublicEntity{false};
};


class BaseEntity : public Object {
public:
    explicit BaseEntity(EntityPrama params = {});
    ~BaseEntity() override = default;

    int MarkAsBeDestory() {
        m_pLiftTime.shouldBeDestory = true;
        return 0;
    };
    bool IsThisEntityAlive() const {
        return !m_pLiftTime.shouldBeDestory;
    };
    int MarkAsPublicRes() {
        m_pLiftTime.isPublicEntity = true;
        return 0;
    };
    bool IsThisEntityPublicRes() const {
        return m_pLiftTime.isPublicEntity;
    };
private:
    std::string m_strClassName{"BaseEntity"};
    EntityPrama m_pEntityPrama{};
    LiftTime m_pLiftTime{};
};
#endif // BASEENTITY_H
