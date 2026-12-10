// ------------------------------------------------------------
// src/core/Scenes/Scene.h
// Created by MeowWow520 on 2026-11-30
//
// Scene class represents a scene in the game.
// ------------------------------------------------------------
#pragma once
#ifndef SCENE_H
#define SCENE_H

#include <spdlog/spdlog.h>
#include <string>
#include <variant>

#include "../Object.h"



#define EFL_SET_SCENE_PRAMMA(field, type)                              \
    case ScPrama::field: {                                             \
        if (auto* v = std::get_if<type>(&value)) {                     \
            m_pScenePrama.field = *v;                                  \
        } else {                                                       \
            spdlog::error("Unsupported value for field {}", #field);   \
            return -1;                                                 \
        }                                                              \
        break;                                                         \
    }

enum class ScPrama : int {
    worldSize = 0,
    worldScale,
    sceneName
};


struct ScenePrama {
    glm::vec2 worldSize{0,0};
    glm::vec2 worldScale{0.0f,0.0f};
    std::string sceneName{"thereisnoname"};
};

using ScPramaValue = std::variant<
        glm::vec2,
        float,
        std::string
>;



class Scene : public Object {
public:
    Scene() = default;
    ~Scene() = default;
    virtual int RenderSDL() { return 0; }

    int SetScenePrama(ScPrama prama, ScPramaValue value) {
        switch (prama) {
            EFL_SET_SCENE_PRAMMA(worldScale, glm::vec2);
            EFL_SET_SCENE_PRAMMA(worldSize,  glm::vec2);
            EFL_SET_SCENE_PRAMMA(sceneName,  std::string);
            default:
                break;
        }
        return 0;
    };
    ScenePrama& GetScenePrama() {
        return m_pScenePrama;
    };

protected:
private:
    ScenePrama m_pScenePrama;
};

#endif // SCENE_H
