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
#include <spdlog/spdlog.h>
#include <SDL3/SDL_stdinc.h>

#include "Object.h"
#include "Entities/BaseEntity.h"



class EntityManager : public Object {
public:
    template <typename T>
        requires std::derived_from<T, BaseEntity>
    T* Create(typename T::Prama prama = {}) {
        static_assert(requires (typename T::Prama& p) { p.entityPrama; },
                      "T::Prama must contain an EntityPrama member");
        spdlog::debug("Creating entity type {}", typeid(T).name());
        auto entity = std::make_unique<T>(std::move(prama));
        entity->AttachGameContext(Context());
        const auto entityID = GenerateEntityID();
        entity->SetEntityPrama_Game_entityID(entityID);

        if (entity->Initialize() != 0) {
            spdlog::error("Entity initialization failed for type {}", typeid(T).name());
            entity->Destroy();
            return nullptr;
        }
        const auto& entityConfig = entity->GetEntityPrama();
        const auto& position = entityConfig.games.position;
        const auto& size = entityConfig.renders.originalSize;
        spdlog::trace(
            "Created entity type = {} id = {} position = ({}, {}) size = ({}, {})",
            typeid(T).name(), entityID, position.x, position.y, size.x, size.y
        );
        T* result = entity.get();
        m_entities.push_back(std::move(entity));
        spdlog::debug("Entity stored in manager type = {} id = {} count = {}",
            typeid(T).name(), entityID, m_entities.size());
        return result;
    }

    int Update() override;
    int Destroy() override;
    int HandleLast();
    int HandleCurrent();
    int GenerateEntityID();
    BaseEntity* FindID(Uint64 id);
    const std::vector<std::unique_ptr<BaseEntity>>& Entities() const {
        return m_entities;
    }
private:
    std::vector<std::unique_ptr<BaseEntity>> m_entities{};
};
#endif // ENTITYMANAGER_H
