#ifndef LEVELTRANSITION_H
#define LEVELTRANSITION_H

#pragma once

#include "component.h"
#include "vec2.h"
#include <string>

class StageState;

class LevelTransition : public Component {
public:
    LevelTransition(GameObject& associated, StageState* stage, int targetStage, Vec2 targetSpawn, float width, float height);
    void Update(float dt) override;
    void Render() override;
    void NotifyCollision(GameObject& other) override;

private:
    StageState* stage;
    int targetStage;
    Vec2 targetSpawn;
    bool triggered;
};

#endif