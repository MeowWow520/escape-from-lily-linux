// ------------------------------------------------------------
// src/core/EntityManager.h
// Created by MeowWow520 on 2026-11-29
//
// EntityManager class manages the creation and lifecycle 
// of game entities.
// ------------------------------------------------------------
#pragma once
#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include <typeinfo>

#include "Entities/BaseEntity.h"
#include "Logger.h"
#include "Object.h"



class EntityManager : public Object {
public:
    template <typename T>
        requires std::derived_from<T, BaseEntity>
    T* Create(typename T::Prama prama = {}, EntityPrama entityPrama = {}) {
        spdlog::debug("Creating entity type {}", typeid(T).name());
        auto entity = std::make_unique<T>(std::move(prama), std::move(entityPrama));
        entity->AttachGameContext(Context());

        if (entity->Initialize() != 0) {
            spdlog::error("Entity initialization failed for type {}", typeid(T).name());
            entity->Destroy();
            return nullptr;
        }
        const auto entityID = GenerateEntityID();
        entity->SetEntityPrama_Game_entityID(entityID);
        const auto& entityConfig = entity->GetEntityPrama();
        const auto& position = entityConfig.games.position;
        const auto& size = entityConfig.renders.originalSize;
        const auto& render = entityConfig.renders;
        spdlog::trace(
            "Created entity type={} id={} position=({}, {}) size=({}, {})",
            typeid(T).name(), entityID, position.x, position.y, size.x, size.y
        );
        LOGGER(spdlog::level::info, false, nullptr,
            "Entity id={} visible={} mirror={}",
            entityID, render.isVisible, render.isMirror);
        LOGGER(spdlog::level::info, false, nullptr,
            "Entity id={} color=({}, {}, {}, {}) texture='{}'",
            entityID, render.SDLColor.r, render.SDLColor.g,
            render.SDLColor.b, render.SDLColor.a, render.texturePath);
        T* result = entity.get();
        m_entities.push_back(std::move(entity));
        spdlog::debug("Entity stored in manager type={} id={} count={}",
            typeid(T).name(), entityID, m_entities.size());
        return result;
    }

    int Update() override;
    int Destroy() override;
    int HandleLast();
    int HandleCurrent();
    int GenerateEntityID();
    const std::vector<std::unique_ptr<BaseEntity>>& Entities() const {
        return m_entities;
    }
private:
    std::vector<std::unique_ptr<BaseEntity>> m_entities{};
};
#endif // ENTITYMANAGER_H
