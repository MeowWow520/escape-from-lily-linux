// Created by MeowWow520 on 2026-11-29

#include "Scenetitle.h"



int Scenetitle::Initialize() {
    SetScenePrama(ScPrama::sceneName, "Scenetitle");
    SetScenePrama(ScPrama::worldScale, glm::vec2(3,3));
    spdlog::info(
        "{} worldScale be set as ({}, {})",
        GetScenePrama().sceneName,
        GetScenePrama().worldScale.x,
        GetScenePrama().worldScale.y
    );
    SetScenePrama(ScPrama::worldSize, glm::vec2(3840,2560));
        spdlog::info(
        "{} worldSize be set as ({}, {})",
        GetScenePrama().sceneName,
        GetScenePrama().worldSize.x,
        GetScenePrama().worldSize.y
    );
    txt = new Text();
    txt->AttachGameContext(Context());
    txt->Initialize();
    return 0;
};

int Scenetitle::HandleEvents(SDL_Event& event) {
    (void)event;
    return 0;
};

int Scenetitle::Update() {
    txt->Update();
    return 0;
};

int Scenetitle::Render() {
    txt->Render();
    return 0;
};

int Scenetitle::Destroy() {
    txt->Destroy();
    return 0;
}