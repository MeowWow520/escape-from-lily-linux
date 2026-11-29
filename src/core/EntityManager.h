// Created by MeowWow520 on 2026-11-29

#pragma once
#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H

#include "Object.h"



class EntityManager : public Object {
public:

    int Initialize() override;
    int Update() override;
    int Destroy() override;
    int HandleLast();
    int HandleCurrent();
    
private:
   
};
#endif // ENTITYMANAGER_H