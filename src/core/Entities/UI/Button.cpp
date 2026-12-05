// ------------------------------------------------------------
// src/core/Entities/UI/Button.cpp
// Created by MeowWow520 on 2026-12-04
// 
// ChatGPT-6.2-Astra Medium assist IsContains()
// ------------------------------------------------------------
#include "Button.h"
#include <nanovg.h>
#include <spdlog/spdlog.h>


Button::Button(Prama buttonPrama)
    : UI(buttonPrama),
      m_ButtonPrama(std::move(buttonPrama)) {}


int Button::Initialize() {
    spdlog::debug("Initializing Button entity id = {} text = '{}' style = {}",
        GetEntityPrama_Game_entityID(),
        GetButtonPrama().textPrama.text,
        GetButtonPrama().textPrama.ttfStype
    );
    return 0;
};

int Button::HandleEvents() {
    const auto& event = Context().managerCtx.event;

    m_clicked = false;
    switch (event.type) {
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            if (event.button.button != SDL_BUTTON_LEFT)
                break;
            const bool contains = ContainsWindowPoint({
                event.button.x,
                event.button.y
            });
            SetIsPressed(contains);
            break;
        }

        case SDL_EVENT_MOUSE_BUTTON_UP: {
            if (event.button.button != SDL_BUTTON_LEFT)
                break;
            m_clicked = GetIsPressed() && ContainsWindowPoint({event.button.x, event.button.y});
            SetIsPressed(false);
            break;
        }

        case SDL_EVENT_WINDOW_FOCUS_LOST: {
            SetIsPressed(false);
            break;
        }

        default:
            break;
    }

    return 0;
}

int Button::Render() {
    return DrawButton();
};

int Button::Update() {
    glm::vec2 mousePosition{0.0f};
    SDL_GetMouseState(
        &mousePosition.x,
        &mousePosition.y
    );
    SetIsHovered(ContainsWindowPoint(mousePosition));
    return 0;
};

int Button::Destroy() {
    return 0;
};

int Button::DrawButton() {
    auto* vgctx = Context().managerCtx.nvgContext;
    nvgBeginPath(vgctx);
    nvgRoundedRectVarying(vgctx, 
        GetEntityPrama_Game_position().x, 
        GetEntityPrama_Game_position().y,
        GetButtonSize().x,
        GetButtonSize().y, 
        GetRoundedRectRad().x,
        GetRoundedRectRad().y,
        GetRoundedRectRad().z,
        GetRoundedRectRad().w
    );
    const auto color =
        GetIsPressed() && GetIsHovered()
            ? GetPressedColor()
            : GetIsHovered()
                ? GetOnHoverColor()
                : GetBackgrdColor();
    
    nvgFillColor(vgctx,NVGcolor{
        (color.r / 255.0f),
        (color.g / 255.0f),
        (color.b / 255.0f),
        (color.a / 255.0f)
    });
    nvgFill(vgctx);
    return 0;
};

glm::vec2 Button::GetButtonCenter() {
    return {
        GetEntityPrama_Game_position().x + (GetButtonSize().x / 2),
        GetEntityPrama_Game_position().y + (GetButtonSize().y / 2)
    };
};

bool Button::IsContains(const glm::vec2& point) {
    const auto pos = GetEntityPrama_Game_position();
    const auto size = GetButtonSize();
    const auto rad = GetRoundedRectRad();

    if (size.x <= 0.0f || size.y <= 0.0f)
        return false;

    const float x = point.x - pos.x;
    const float y = point.y - pos.y;

    // is in rect?
    if (x < 0 || x > size.x || y < 0 || y > size.y)
        return false;

    auto checkCorner = [&](float dx, float dy, float r) {
        const float rx = std::min(r, size.x * 0.5f);
        const float ry = std::min(r, size.y * 0.5f);

        if (rx <= 0.0f || ry <= 0.0f)
            return true;

        if (dx >= rx || dy >= ry)
            return true;

        const float nx = (dx - rx) / rx;
        const float ny = (dy - ry) / ry;

        return nx * nx + ny * ny <= 1.0f;
    };

    return checkCorner(x,          y,          rad.x) && // lefttop
           checkCorner(size.x - x, y,          rad.y) && // righttop
           checkCorner(size.x - x, size.y - y, rad.z) && // rightdown
           checkCorner(x,          size.y - y, rad.w);   // leftdown
};

bool Button::ContainsWindowPoint(glm::vec2 point) {
    const auto& window = Context().windowCtx;
    int width, height;
    if (!SDL_GetWindowSize(window.window, &width, &height) || width <= 0 || height <= 0)
        return false;
    const auto [scale, offset] = window.GetViewport(width, height);
    return IsContains((point - offset) / scale);
}

bool Button::IsClicked() {
    return m_clicked;
};

