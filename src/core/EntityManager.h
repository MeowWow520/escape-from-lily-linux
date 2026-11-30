// Created by MeowWow520 on 2026-11-29

#pragma once
#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include <concepts>
#include <memory>
#include <utility>
#include <vector>

#include "Entities/BaseEntity.h"
#include "Object.h"



class EntityManager : public Object {
public:
    template <typename T>
        requires std::derived_from<T, BaseEntity>
    T* Create(typename T::Params params = {}) {
        auto entity = std::make_unique<T>(std::move(params));
        entity->AttachGameContext(Context());

        if (entity->Initialize() != 0) {
            entity->Destroy();
            return nullptr;
        }

        T* result = entity.get();
        m_entities.push_back(std::move(entity));
        return result;
    }

    int Initialize() override;
    int Update() override;
    int Destroy() override;
    int HandleLast();
    int HandleCurrent();

    const std::vector<std::unique_ptr<BaseEntity>>& Entities() const {
        return m_entities;
    }
private:
    std::vector<std::unique_ptr<BaseEntity>> m_entities{};
};
#endif // ENTITYMANAGER_H
