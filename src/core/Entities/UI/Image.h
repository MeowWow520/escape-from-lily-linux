// ------------------------------------------------------------
// src/core/Entities/UI/Image.h
// Created by MeowWow520 on 2026-12-10
//
// Image class represents a Image UI element in the game.
// ------------------------------------------------------------
#pragma once
#ifndef IMAGE_H
#define IMAGE_H

#include <glm/ext/vector_float2.hpp>
#include <SDL3_image/SDL_image.h>

#include "UI.h"



struct ImagePrama : UIPrama {
    std::string imageFilePath{"thereisnofilepath"};
    ImagePrama() {
        type = UIType::Image;
    }
};

class Image : public UI {
public:
    using Prama = ImagePrama;
    explicit Image(Prama ImagePrama = {});
    ~Image() override = default;

    int Initialize() override;
    int HandleEvents() override;
    int Render() override;
    int Update() override;
    int Destroy() override;

private:
    std::string m_imageFilePath;

public:
    // Modified by ChatGPT
    SETGETTER(ImageFilePath, m_imageFilePath);
};
#endif // IMAGE_H
