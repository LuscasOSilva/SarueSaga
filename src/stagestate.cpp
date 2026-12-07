#define INCLUDE_SDL_MIXER

#include <algorithm>
#include <cmath>
#include "SDL_include.h"
#include "stagestate.h"
#include "spriterenderer.h"
#include "tilemap.h"
#include "tileset.h"
#include "inputmanager.h"
#include "camera.h"
#include "character.h"
#include "playercontroller.h"
#include "collision.h"
#include "collider.h"
#include "gamedata.h"
#include "endstate.h"
#include "enemy.h"
#include "game.h"
#include "fruit.h"
#include "hud.h"
#include "gato.h"
#include "fundo.h"
#include "boss.h"
#include "leveltransition.h"

StageState::StageState(int stageNumber, Vec2 playerSpawn)
    : tileSet(nullptr),
      tileMap(nullptr),
      playerObject(nullptr),
      stageNumber(stageNumber),
      playerSpawn(playerSpawn),
      transitionRequested(false),
      nextStage(1),
      nextSpawn(0, 0) {
    GameData::playerVictory = false;
    // 1. BACKGROUNDS (Parallax usando classe FundoInfinito)
    // Como a tela tem 1200x900 e o bg original tem 320x192, precisamos escalar
    float scaleX = 1200.0f / 320.0f; // 3.75f
    float scaleY = 900.0f / 192.0f;  // ~4.69f
    
    GameObject* mapObject = new GameObject();
    mapObject->box.x = 0;
    mapObject->box.y = 0;

    // =========================================================================
    // CONFIGURAÇÃO ESPECÍFICA DE CADA FASE
    // =========================================================================
    if (stageNumber == 1) {
        // ----------------- FASE 1 (CAVERNA) -----------------
        // 1. Spawn inicial da Fase 1 (só usado quando o jogo começa; portais enviam o próprio spawn)
        if (this->playerSpawn.x < 0 || this->playerSpawn.y < 0) {
            this->playerSpawn = Vec2(8.0f, 13.0f); // <-- MUDE AQUI (menor Y = sobe | maior Y = desce)
        }
        // 2. BACKGROUNDS (Mesma lógica de parallax da Fase 2 — ajuste box.y e velocidades como preferir)
        GameObject* bg1 = new GameObject();
        bg1->box.y = 130.0f;
        bg1->AddComponent(new FundoInfinito(*bg1, "map/fase1/bg1fase1.png", 0.15f, scaleX, scaleY));
        AddObject(bg1);

        GameObject* bg2 = new GameObject();
        bg2->box.y = 130.0f;
        bg2->AddComponent(new FundoInfinito(*bg2, "map/fase1/bg2fase1.png", 0.25f, scaleX, scaleY));
        AddObject(bg2);

        // 3. MAPA DE TILES DA FASE 1
        tileSet = new TileSet(32, 32, "map/fase1/tileset1.png");
        tileSet->SetScale(4.0f);
        tileMap = new TileMap(*mapObject, "map/fase1/fase1.tmj", tileSet);

        mapObject->AddComponent(tileMap);
        AddObject(mapObject);

        // 4. HITBOX DE TRANSIÇÃO: FIM DA FASE 1 -> INÍCIO DA FASE 2
        // Tudo em coordenadas de TILE (coluna, linha), igual aos inimigos!
        float tw = tileSet->GetTileWidth();
        float th = tileSet->GetTileHeight();

        GameObject* portalSaida = new GameObject();
        portalSaida->box.x = 71.5 * tw; // <-- ALTERE A COLUNA DA SAÍDA DA CAVERNA AQUI
        portalSaida->box.y = 3 * th;  // <-- ALTERE A LINHA DA SAÍDA DA CAVERNA AQUI
        Vec2 destinoNaFase2(1, 9);    // Coluna 2, Linha 7 (spawn original da Fase 2)
        portalSaida->AddComponent(new LevelTransition(
            *portalSaida,
            this,
            2,            // Fase de destino (Fase 2)
            destinoNaFase2,
            1.0f * tw,    // <-- LARGURA da hitbox (em tiles)
            4.0f * th     // <-- ALTURA da hitbox (em tiles)
        ));
        AddObject(portalSaida);

        // 5. INIMIGOS E FRUTAS DA FASE 1 (Deixado livre para você posicionar depois)
        // COORDENADAS DOS INIMIGOS DA FASE 2
        std::vector<std::pair<int, int>> posPombos = {
            {19, 11}, {36, 11}, {44, 11}, {51, 10}, {62, 4}
        };

        std::vector<std::pair<int, int>> posGatos = {
            {12, 14}, {27, 13}, {65, 6}
        };

        // FRUTAS DA FASE 2
        std::vector<std::pair<int, int>> posFrutas = {
            {21, 12}, {42, 12}, {52, 8}
        };

        // GERANDO OS POMBOS (Passando o tileMap)
        for (auto& pos : posPombos) {
            GameObject* pomboObj = new GameObject();
            float spawnX = pos.first * tileSet->GetTileWidth();
            float spawnY = pos.second * tileSet->GetTileHeight();

            Enemy* pombo = new Enemy(*pomboObj, spawnX, spawnY, tileMap);
            pomboObj->AddComponent(pombo);
            AddObject(pomboObj);
        }

        // GERANDO OS GATOS (Passando o tileMap)
        for (auto& pos : posGatos) {
            GameObject* gatoObj = new GameObject();
            float spawnX = pos.first * tileSet->GetTileWidth();
            float spawnY = pos.second * tileSet->GetTileHeight();

            Gato* gato = new Gato(*gatoObj, spawnX, spawnY, tileMap);
            gatoObj->AddComponent(gato);
            AddObject(gatoObj);
        }

        // GERANDO AS FRUTAS
        for (auto& pos : posFrutas) {
            GameObject* fruitObj = new GameObject();
            float spawnX = pos.first * tileSet->GetTileWidth();
            float spawnY = pos.second * tileSet->GetTileHeight();

            Fruit* fruit = new Fruit(*fruitObj, spawnX, spawnY);
            fruitObj->AddComponent(fruit);
            AddObject(fruitObj);
        }

    } else if (stageNumber == 2) {
        // ----------------- FASE 2 (MANTIDA EXATAMENTE COMO ESTAVA) -----------------
        // 1. BACKGROUNDS (Parallax usando classe FundoInfinito)
        GameObject* bg1 = new GameObject();
        bg1->box.y = -120.0f; // Ajuste vertical para a camada da frente
        bg1->AddComponent(new FundoInfinito(*bg1, "map/fase2/bg4fase2.png", 0.05f, scaleX, scaleY));
        AddObject(bg1);

        GameObject* bg2 = new GameObject();
        bg2->box.y = -120.0f; // Ajuste vertical para a camada da frente
        bg2->AddComponent(new FundoInfinito(*bg2, "map/fase2/bg3fase2.png", 0.15f, scaleX, scaleY));
        AddObject(bg2);

        GameObject* bg3 = new GameObject();
        bg3->AddComponent(new FundoInfinito(*bg3, "map/fase2/bg2fase2.png", 0.30f, scaleX, scaleY));
        AddObject(bg3);

        GameObject* bg4 = new GameObject();
        bg4->box.y = 180.0f; // Ajuste vertical para a camada da frente
        bg4->AddComponent(new FundoInfinito(*bg4, "map/fase2/bg1fase2.png", 0.50f, scaleX, scaleY));
        AddObject(bg4);

        GameObject* bg5 = new GameObject();
        bg5->box.y = 310.0f; // Ajuste vertical para a camada da frente
        bg5->AddComponent(new FundoInfinito(*bg5, "map/fase2/bg1fase2.png", 0.50f, scaleX + 0.50f, scaleY));
        AddObject(bg5);

        GameObject* bg6 = new GameObject();
        bg6->box.y = 440.0f; // Ajuste vertical para a camada da frente
        bg6->AddComponent(new FundoInfinito(*bg6, "map/fase2/bg1fase2.png", 0.50f, scaleX + 1.0f, scaleY));
        AddObject(bg6);

        // 2. MAPA DE TILES (Carregamento Dinâmico via JSON)
        tileSet = new TileSet(32, 32, "map/fase2/tileset2.png");
        tileSet->SetScale(4.0f);
        tileMap = new TileMap(*mapObject, "map/fase2/fase2.tmj", tileSet);

        mapObject->AddComponent(tileMap);
        AddObject(mapObject);

        // HITBOX DE TRANSIÇÃO: INÍCIO DA FASE 2 -> VOLTA PARA O FINAL DA FASE 1
        float tw = tileSet->GetTileWidth();
        float th = tileSet->GetTileHeight();

        GameObject* portalVolta = new GameObject();
        portalVolta->box.x = 0 * tw;  // <-- ALTERE A COLUNA DE RETORNO DA FASE 2 AQUI (borda esquerda)
        portalVolta->box.y = 7 * th;  // <-- ALTERE A LINHA DE RETORNO DA FASE 2 AQUI
        Vec2 destinoNaFase1(70, 4);   // Nasce 2 tiles antes da saída da Fase 1 (evita loop infinito)
        portalVolta->AddComponent(new LevelTransition(
            *portalVolta,
            this,
            1,              // Volta para a Fase 1
            destinoNaFase1,
            0.5f * tw,
            5.0f * th
        ));
        AddObject(portalVolta);

        // COORDENADAS DOS INIMIGOS DA FASE 2
        std::vector<std::pair<int, int>> posPombos = {
            {13, 7}, {20, 7}, {26, 6}, {32, 6}, {37, 7}
        };

        std::vector<std::pair<int, int>> posGatos = {
            {11, 6}, {71, 9}, {48, 9}, {53, 10}, {63, 12}, {81, 11},
            {84, 9}, {80, 6}, {85, 6}, {88, 5}
        };

        // FRUTAS DA FASE 2
        std::vector<std::pair<int, int>> posFrutas = {
            {90, 12}, {91, 9}, {80, 4}
        };

        // GERANDO OS POMBOS (Passando o tileMap)
        for (auto& pos : posPombos) {
            GameObject* pomboObj = new GameObject();
            float spawnX = pos.first * tileSet->GetTileWidth();
            float spawnY = pos.second * tileSet->GetTileHeight();

            Enemy* pombo = new Enemy(*pomboObj, spawnX, spawnY, tileMap);
            pomboObj->AddComponent(pombo);
            AddObject(pomboObj);
        }

        // GERANDO OS GATOS (Passando o tileMap)
        for (auto& pos : posGatos) {
            GameObject* gatoObj = new GameObject();
            float spawnX = pos.first * tileSet->GetTileWidth();
            float spawnY = pos.second * tileSet->GetTileHeight();

            Gato* gato = new Gato(*gatoObj, spawnX, spawnY, tileMap);
            gatoObj->AddComponent(gato);
            AddObject(gatoObj);
        }

        // GERANDO AS FRUTAS
        for (auto& pos : posFrutas) {
            GameObject* fruitObj = new GameObject();
            float spawnX = pos.first * tileSet->GetTileWidth();
            float spawnY = pos.second * tileSet->GetTileHeight();

            Fruit* fruit = new Fruit(*fruitObj, spawnX, spawnY);
            fruitObj->AddComponent(fruit);
            AddObject(fruitObj);
        }

        // CHEFE FINAL DA FASE 2
        GameObject* bossObj = new GameObject();
        // Posiciona ele fora da tela na direita (Tile 96), esperando o gatilho
        float bossX = 96 * tileSet->GetTileWidth();
        float bossY = 0 * tileSet->GetTileHeight();
        Boss* boss = new Boss(*bossObj, bossX, bossY, tileMap);
        bossObj->AddComponent(boss);
        AddObject(bossObj);
    }

    // =========================================================================
    // 3. ENTIDADES COMUNS A TODAS AS FASES (Saruê, Câmera e HUD)
    // =========================================================================
    playerObject = new GameObject();

    // Converte playerSpawn (em coordenadas de TILE) para pixels no mundo
    playerObject->box.x = this->playerSpawn.x * tileSet->GetTileWidth();
    playerObject->box.y = this->playerSpawn.y * tileSet->GetTileHeight();

    Character* playerCharacter = new Character(*playerObject, "img/sarue.png", tileMap);
    playerObject->AddComponent(playerCharacter);

    PlayerController* playerController = new PlayerController(*playerObject);
    playerObject->AddComponent(playerController);
    AddObject(playerObject);

    Camera::Follow(playerObject);

    GameObject* hudObject = new GameObject();
    HUD* hudUI = new HUD(*hudObject);
    hudObject->AddComponent(hudUI);
    AddObject(hudObject);
}

StageState::~StageState() {}

void StageState::RequestTransition(int targetStage, Vec2 targetSpawn) {
    transitionRequested = true;
    nextStage = targetStage;
    nextSpawn = targetSpawn;
}

void StageState::Start() {
    LoadAssets();
    StartArray();
    if (playerObject != nullptr) {
        Camera::Follow(playerObject);
    }
    backgroundMusic.Play(-1);
}

void StageState::LoadAssets() {
    if (stageNumber == 1) {
        backgroundMusic.Open("audio/stagemusic.mp3"); // <-- Troque aqui quando quiser outra música na Fase 1
    } else {
        backgroundMusic.Open("audio/stagemusic.mp3");
    }
}

void StageState::Update(float dt) {
    InputManager& input = InputManager::GetInstance();
    
    if (input.QuitRequested()) {
        quitRequested = true;
    }
    if (input.KeyPress(ESCAPE_KEY)) {
        popRequested = true;
        backgroundMusic.Stop(0);
    }
    
    UpdateArray(dt);
    
    if (Character::player == nullptr) {
        GameData::playerVictory = false;
        popRequested = true;
        backgroundMusic.Stop(0);
        Game::GetInstance().Push(new EndState());
    }

    if (GameData::playerVictory) {
        popRequested = true;
        backgroundMusic.Stop(0);
        Game::GetInstance().Push(new EndState());
        return; // Encerra o frame imediatamente
    }
    
    for (unsigned i = 0; i < objectArray.size(); i++) {
        for (unsigned j = i + 1; j < objectArray.size(); j++) {
            Collider* colliderA = objectArray[i]->GetComponent<Collider>();
            Collider* colliderB = objectArray[j]->GetComponent<Collider>();
            
            if (colliderA != nullptr && colliderB != nullptr) {
                float angleA = objectArray[i]->angleDeg * (M_PI / 180.0f);
                float angleB = objectArray[j]->angleDeg * (M_PI / 180.0f);
                if (Collision::IsColliding(colliderA->box, colliderB->box, angleA, angleB)) {
                    objectArray[i]->NotifyCollision(*objectArray[j]);
                    objectArray[j]->NotifyCollision(*objectArray[i]);
                }
            }
        }
    }

    // Troca segura de fase após processar as colisões
    if (transitionRequested) {
        popRequested = true;
        backgroundMusic.Stop(0);
        Game::GetInstance().Push(new StageState(nextStage, nextSpawn));
        return;
    }
    
    for (int i = 0; i < (int)objectArray.size(); i++) {
        if (objectArray[i]->IsDead()) {
            objectArray.erase(objectArray.begin() + i);
            i--;
        }
    }
    
    Camera::Update(dt);

    // =========================================================================
    // LIMITES DA CÂMERA (BORDAS DO MAPA)
    // =========================================================================
    if (tileMap != nullptr && tileSet != nullptr) {
        float mapWidthPixels = tileMap->GetWidth() * tileSet->GetTileWidth();
        float mapHeightPixels = tileMap->GetHeight() * tileSet->GetTileHeight();

        float screenWidth = 1200.0f;
        float screenHeight = 900.0f;

        // Limita a borda Esquerda e Direita
        if (mapWidthPixels > screenWidth) {
            if (Camera::pos.x < 0.0f) {
                Camera::pos.x = 0.0f;
            } else if (Camera::pos.x > mapWidthPixels - screenWidth) {
                Camera::pos.x = mapWidthPixels - screenWidth;
            }
        } else {
            Camera::pos.x = (mapWidthPixels - screenWidth) / 2.0f;
        }

        // Limita APENAS a borda Inferior (O teto agora é infinito!)
            if (mapHeightPixels > screenHeight) {
                // A trava de (Camera::pos.y < 0.0f) foi removida para você poder subir o prédio!
                
                // Trava para não passar do chão
                if (Camera::pos.y > mapHeightPixels - screenHeight) {
                    Camera::pos.y = mapHeightPixels - screenHeight;
                }
            } else {
                Camera::pos.y = (mapHeightPixels - screenHeight) / 2.0f;
            }
    }
}

void StageState::Render() {
    RenderArray(); 
}

void StageState::Pause() {}

void StageState::Resume() {}