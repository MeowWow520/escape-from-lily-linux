// ------------------------------------------------------------
// src/core/EntityManager.h
// Created by MeowWow520 on 2026-11-30
// ------------------------------------------------------------
#include "EntityManager.h"



int EntityManager::Update() {
    return HandleLast();
};

int EntityManager::Destroy() {
    spdlog::debug("Destroying EntityManager contents count = {}", m_entities.size());
    for (auto& entity : m_entities) {
        if (entity != nullptr) {
            spdlog::debug("Destroying entity id = {} name = '{}'",
                entity->GetEntityPrama_Game_entityID(),
                entity->GetEntityPrama_Game_name());
            entity->Destroy();
        }
    }
    m_entities.clear();
    spdlog::debug("EntityManager contents destroyed");
    return 0;
};

int EntityManager::HandleLast() {
    for (auto it = m_entities.begin(); it != m_entities.end();) {
        if (!(*it)->GetEntityPrama_Game_shouldBeDestory()) {
            ++it;
            continue;
        }

        (*it)->Destroy();
        spdlog::debug("Removed expired entity id = {} name = '{}'",
            (*it)->GetEntityPrama_Game_entityID(),
            (*it)->GetEntityPrama_Game_name());
        it = m_entities.erase(it);
    }
    return 0;
};

int EntityManager::HandleCurrent() {
    return 0;
};

int EntityManager::GenerateEntityID() {
    static Uint64 entityIDCounter = 0;
    return ++entityIDCounter;
};

BaseEntity* EntityManager::FindID(Uint64 id) {
    for (const auto& entity : m_entities) {
        if (entity->GetEntityPrama_Game_entityID() == id) return entity.get();
    }
    spdlog::warn("No Entity with the id: {}", id);
    return nullptr;
};