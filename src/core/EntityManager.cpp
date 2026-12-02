// Created by MeowWow520 on 2026-11-30

#include "EntityManager.h"



int EntityManager::Update() {
    return HandleLast();
};

int EntityManager::Destroy() {
    for (auto& entity : m_entities) {
        if (entity != nullptr) {
            entity->Destroy();
        }
    }
    m_entities.clear();
    return 0;
};

int EntityManager::HandleLast() {
    for (auto it = m_entities.begin(); it != m_entities.end();) {
        if (!(*it)->GetEntityPrama_Game_shouldBeDestory()) {
            ++it;
            continue;
        }

        (*it)->Destroy();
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