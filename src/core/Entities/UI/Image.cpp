// ------------------------------------------------------------
// src/core/Entities/UI/Image.cpp
// Created by MeowWow520 on 2026-12-10
// ------------------------------------------------------------
#include "Image.h"
#include <SDL3/SDL_render.h>
#include <spdlog/spdlog.h>



// Modified by ChatGPT
Image::Image(Prama imagePrama)
    : UI(imagePrama),
      m_imageFilePath(std::move(imagePrama.imageFilePath)) {}

int Image::Initialize() {
    spdlog::debug("Initializing Image entity id = {}, entity Name = {}",
        GetEntityPrama_Game_entityID(),
        GetEntityPrama_Game_name()
    );
    SetEntityPrama_Render_SDLTexture(
        IMG_LoadTexture(
        Context().windowCtx.renderer,
        GetImageFilePath().c_str())
    );
    if (!GetEntityPrama_Render_SDLTexture()) {
        spdlog::error("IMG_LoadTexture() failed: {}", SDL_GetError());
        return -1;
    };
    float x = 0.0f;
    float y = 0.0f;
    if (!SDL_GetTextureSize(
        GetEntityPrama_Render_SDLTexture(),
        &x,&y
    )) {
        spdlog::error("SDL_GetTextureSize() failed: {}", SDL_GetError());
        return -1;
    }
    SetEntityPrama_Render_originalSize(glm::vec2{x,y});
    return 0;
};

int Image::HandleEvents() {
    const auto& event = Context().managerCtx.event;
    (void)event;
    // do sth.
    return 0;
};

int Image::Render() {
    auto& renderer = Context().windowCtx.renderer;
    int width, height;
    SDL_GetWindowSize(Context().windowCtx.window, &width, &height);
    const auto logicalSize = Context().windowCtx.logicalSize;
    const float scale = std::min(width / logicalSize.x, height / logicalSize.y);
    const float offsetX = (width - logicalSize.x * scale) * 0.5f;
    const float offsetY = (height - logicalSize.y * scale) * 0.5f;
    SDL_FRect destination{
        .x = offsetX + GetEntityPrama_Game_position().x * scale,
        .y = offsetY + GetEntityPrama_Game_position().y * scale,
        .w = GetEntityPrama_Render_originalSize().x * scale,
        .h = GetEntityPrama_Render_originalSize().y * scale
    };
    if (!SDL_RenderTexture(
        renderer, 
        GetEntityPrama_Render_SDLTexture(), 
        nullptr,
        &destination)) {
        spdlog::error("SDL_RenderTexture failed: {}", SDL_GetError());
        return -1;
    }
    return 0;
};

int Image::Update() {
    return 0;
};

int Image::Destroy() {
    SDL_DestroyTexture(GetEntityPrama_Render_SDLTexture());
    SetEntityPrama_Render_SDLTexture(nullptr);
    return 0;
};
