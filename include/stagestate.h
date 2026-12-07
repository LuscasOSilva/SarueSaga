#ifndef STAGESTATE_H
#define STAGESTATE_H

#pragma once
#include <memory>
#include <vector>
#include "sprite.h"
#include "music.h"
#include "gameobject.h"
#include "tileset.h"
#include "tilemap.h"
#include "state.h"
#include "vec2.h"

class StageState : public State {
public:
    // Valores padrão: inicia na Fase 1, mudamos para -1 para não 
    // precisar usar o "make clean" toda vez que quisermos testar 
    // uma posição de spawn diferente. Se for -1, o spawn padrão 
    // da fase será usado.
    StageState(int stageNumber = 1, Vec2 playerSpawn = Vec2(-1, -1));
    ~StageState();

    void LoadAssets() override;
    void Update(float dt) override;
    void Render() override;
    void Start() override;
    void Pause() override;
    void Resume() override;

    void RequestTransition(int targetStage, Vec2 targetSpawn);
    
private:
    Music backgroundMusic;
    TileSet* tileSet;
    TileMap* tileMap;

    GameObject* playerObject;
    int stageNumber;
    Vec2 playerSpawn;

    bool transitionRequested;
    int nextStage;
    Vec2 nextSpawn;
};

#endif