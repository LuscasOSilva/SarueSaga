#define INCLUDE_SDL
#define DEBUG_TRANSITION // <-- Comente esta linha (//) quando quiser deixar os portais invisíveis

#include "SDL_include.h"
#include "leveltransition.h"
#include "gameobject.h"
#include "collider.h"
#include "character.h"
#include "stagestate.h"
#include "game.h"
#include "camera.h"

LevelTransition::LevelTransition(GameObject& associated, StageState* stage, int targetStage, Vec2 targetSpawn, float width, float height)
    : Component(associated), stage(stage), targetStage(targetStage), targetSpawn(targetSpawn), triggered(false) {
    associated.box.w = width;
    associated.box.h = height;
    associated.AddComponent(new Collider(associated));
}

void LevelTransition::Update(float dt) {}

void LevelTransition::Render() {
#ifdef DEBUG_TRANSITION
    SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
    if (renderer == nullptr) return;

    SDL_Rect rect;
    rect.x = static_cast<int>(associated.box.x - Camera::pos.x);
    rect.y = static_cast<int>(associated.box.y - Camera::pos.y);
    rect.w = static_cast<int>(associated.box.w);
    rect.h = static_cast<int>(associated.box.h);

    // Salva a cor e transparência atuais do renderer
    Uint8 r, g, b, a;
    SDL_BlendMode oldBlend;
    SDL_GetRenderDrawColor(renderer, &r, &g, &b, &a);
    SDL_GetRenderDrawBlendMode(renderer, &oldBlend);

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // Preenchimento verde neon semitransparente
    SDL_SetRenderDrawColor(renderer, 0, 255, 100, 120);
    SDL_RenderFillRect(renderer, &rect);

    // Borda sólida em destaque
    SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
    SDL_RenderDrawRect(renderer, &rect);

    // Restaura as configurações originais
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
    SDL_SetRenderDrawBlendMode(renderer, oldBlend);
#endif
}

void LevelTransition::NotifyCollision(GameObject& other) {
    if (triggered || stage == nullptr) return;

    if (other.GetComponent<Character>() != nullptr) {
        triggered = true;
        stage->RequestTransition(targetStage, targetSpawn);
    }
}