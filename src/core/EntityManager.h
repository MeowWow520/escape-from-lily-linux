// Created by MeowWow520 on 2026-11-29

#pragma once
#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "Logger.h"
#include "Entities/BaseEntity.h"
#include "Object.h"



class EntityManager : public Object {
public:
    template <typename T>
        requires std::derived_from<T, BaseEntity>
    T* Create(typename T::Prama prama = {}, EntityPrama entityPrama = {}) {
        auto entity = std::make_unique<T>(std::move(prama), std::move(entityPrama));
        entity->AttachGameContext(Context());

        if (entity->Initialize() != 0) {
            entity->Destroy();
            return nullptr;
        }
        entity->SetEntityPrama_Game_entityID(GenerateEntityID());
        T* result = entity.get();
        m_entities.push_back(std::move(entity));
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
