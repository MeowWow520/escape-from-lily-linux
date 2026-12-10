// ------------------------------------------------------------
// src/core/Entities/Text.cpp
// Created by MeowWow520 on 2026-11-29
//
// ChatGPT-6.2-Astra Medium assist RebuildImage()
// ------------------------------------------------------------
#include "Text.h"

#include <cstring>
#include <memory>
#include <vector>
#include <nanovg.h>
#include <spdlog/spdlog.h>



Text::Text(Prama textPrama)
    : BaseEntity(std::move(textPrama.entityPrama)),
    m_pTextPrama(std::move(textPrama)) {
};

int Text::Initialize() {
    return RebuildImage();
};

int Text::RebuildImage() {
    auto* vg = Context().managerCtx.nvgContext;
    if (!vg) {
        spdlog::error("Text requires a NanoVG context");
        return -1;
    }
    if (m_pTextPrama.text.empty()) {
        if (GetRebuildImageInt()) {
            nvgDeleteImage(vg, GetRebuildImageInt());
            SetRebuildImageInt(0);
        }
        SetEntityPrama_Render_textureSize(glm::vec2(0.0f));

        SetEntityPrama_Render_isTextureDirty(false);
        return 0;
    }

    using Font = std::unique_ptr<TTF_Font, decltype(&TTF_CloseFont)>;
    Font font(TTF_OpenFont(m_pTextPrama.fontPath.c_str(), m_pTextPrama.fontSize),
        TTF_CloseFont);
    if (!font) {
        spdlog::error("TTF_OpenFont failed for {}: {}",
            m_pTextPrama.fontPath, SDL_GetError());
        return -1;
    }
    TTF_SetFontStyle(font.get(), m_pTextPrama.ttfStype);

    // rasterize white glyphs once; NanoVG applies the current entity color.
    using Surface = std::unique_ptr<SDL_Surface, decltype(&SDL_DestroySurface)>;
    Surface surface(TTF_RenderText_Blended_Wrapped(font.get(),
        m_pTextPrama.text.c_str(), m_pTextPrama.text.size(),
        SDL_Color{255, 255, 255, 255},
        m_pTextPrama.wrapWinth),
        SDL_DestroySurface
    );
    if (!surface) {
        spdlog::error("Text rasterization failed: {}", SDL_GetError());
        return -1;
    }
    Surface rgba(SDL_ConvertSurface(surface.get(), SDL_PIXELFORMAT_RGBA32),
        SDL_DestroySurface);
    if (!rgba || !SDL_LockSurface(rgba.get())) {
        spdlog::error("Text surface conversion/locking failed: {}", SDL_GetError());
        return -1;
    }

    const size_t rowBytes = static_cast<size_t>(rgba->w) * 4;
    std::vector<unsigned char> pixels(rowBytes * rgba->h);
    const auto* source = static_cast<const unsigned char*>(rgba->pixels);
    for (int row = 0; row < rgba->h; ++row) {
        std::memcpy(pixels.data() + row * rowBytes,
            source + row * rgba->pitch, rowBytes);
    }
    SDL_UnlockSurface(rgba.get());

    const int image = nvgCreateImageRGBA(vg, rgba->w, rgba->h, 0, pixels.data());
    if (!image) {
        spdlog::error("NanoVG text image creation failed");
        return -1;
    }
    if (GetRebuildImageInt()) {
        nvgDeleteImage(vg, GetRebuildImageInt());
    }
    SetRebuildImageInt(image);
    SetEntityPrama_Render_textureSize(glm::vec2(rgba->w, rgba->h));
    SetEntityPrama_Render_isTextureDirty(false);
    spdlog::debug("Text image rebuilt id = {} pixel_size = {} x {}",
        GetEntityPrama_Game_entityID(), rgba->w, rgba->h);
    return 0;
};

int Text::Update() {
    if (!IsDisplayTimeInf() && !m_pTextPrama.isOutOfDisplay) {
        m_pTextPrama.displayTime -= Context().windowCtx.deltatime;
        if (m_pTextPrama.displayTime <= 0.0f) {
            m_pTextPrama.displayTime = 0.0f;
            m_pTextPrama.isOutOfDisplay = true;
            SetEntityPrama_Game_shouldBeDestory(true);
            spdlog::debug("Text display time expired id = {}",
                GetEntityPrama_Game_entityID());
        }
    }
    return 0;
};

int Text::Render() {
    if (m_pTextPrama.isOutOfDisplay)
        return 0;
    if (GetEntityPrama_Render_isTextureDirty() && RebuildImage() != 0)
        return -1;
    if (!GetRebuildImageInt())
        return 0;


    auto* vg = Context().managerCtx.nvgContext;
    const auto& entity = GetEntityPrama();
    const auto& color = entity.renders.SDLColor;
    const auto& position = entity.games.position;
    NVGpaint paint = nvgImagePattern(vg, position.x, position.y,
        GetEntityPrama_Render_textureSize().x,
        GetEntityPrama_Render_textureSize().y,
        0.0f, GetRebuildImageInt(), 1.0f
    );
    paint.innerColor = paint.outerColor =
        nvgRGBA(color.r, color.g, color.b, color.a);

    nvgSave(vg);
    nvgBeginPath(vg);
    nvgRect(vg, position.x, position.y,
        GetEntityPrama_Render_textureSize().x,
        GetEntityPrama_Render_textureSize().y
    );
    nvgFillPaint(vg, paint);
    nvgFill(vg);
    nvgRestore(vg);
    return 0;
};

int Text::Destroy() {
    if (GetRebuildImageInt()) {
        nvgDeleteImage(Context().managerCtx.nvgContext, GetRebuildImageInt());
        SetRebuildImageInt(0);
        spdlog::debug("Text image released id = {}", GetEntityPrama_Game_entityID());
    }
    SetEntityPrama_Render_textureSize(glm::vec2(0.0f));
    SetEntityPrama_Render_isTextureDirty(true);
    return 0;
};

bool Text::IsDisplayTimeInf() {
    return m_pTextPrama.displayTime == -1.0f;
};

int Text::ChangeText(std::string new_str) {
    SetText(new_str);
    SetEntityPrama_Render_isTextureDirty(true);
    return 0;
};
