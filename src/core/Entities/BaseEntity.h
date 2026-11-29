// Created by meowwow520 on 2026-11-25       

#pragma once
#ifndef BASEENTITY_H
#define BASEENTITY_H

#include <string>
#include <cmath>
#include <glm/glm.hpp>
#include <SDL3/SDL.h>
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
    bool shouldBeDestory{false};
};

struct EntityPrama {
    RenderPrama Renders{};
    EntityGame Games{};
};

class BaseEntity : public Object {
public:
    BaseEntity();
    ~BaseEntity();
    bool IsDestory() { return m_EntityPrama.Games.shouldBeDestory; };
    void SetDestory() {  m_EntityPrama.Games.shouldBeDestory = true; };
private:
    std::string m_strEntityName{"Default Entity Name"};
    EntityPrama m_EntityPrama{};
};
#endif // BASEENTITY_H