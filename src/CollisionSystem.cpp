// 📂 src/CollisionSystem.cpp (MODIFICADO)
#include "CollisionSystem.h"
#include "World.h"
#include "TransformComponent.h"
#include "ColliderComponent.h"
#include "PlayerComponent.h"   
#include "EnemyComponent.h"    

// Constructor modificado
CollisionSystem::CollisionSystem(bool& isGameOverRef)
    : mIsGameOver(isGameOverRef) {}

bool CollisionSystem::checkAABB(const SDL_Rect& a, const SDL_Rect& b) {
    // Comprobación AABB
    if (a.x + a.w <= b.x || 
        b.x + b.w <= a.x || 
        a.y + a.h <= b.y || 
        b.y + b.h <= a.y) 
    {
        return false;
    }
    return true;
}

void CollisionSystem::update(World& world, float dt) {
    // No comprobar colisiones si el juego ha terminado
    if (mIsGameOver) return;

    Entity* player = nullptr;
    TransformComponent* playerTransform = nullptr;
    ColliderComponent* playerCollider = nullptr;

    // 1. Encontrar al jugador
    for (auto& entity : world.getEntities()) {
        if (entity->hasComponent<PlayerComponent>()) {
            player = entity.get();
            playerTransform = player->getComponent<TransformComponent>();
            playerCollider = player->getComponent<ColliderComponent>();
            break;
        }
    }

    if (player == nullptr || playerTransform == nullptr || playerCollider == nullptr) {
        return;
    }

    // 2. Crear el hitbox real del jugador
    SDL_Rect playerHitbox = {
        static_cast<int>(playerTransform->position.x) + playerCollider->hitbox.x,
        static_cast<int>(playerTransform->position.y) + playerCollider->hitbox.y,
        playerCollider->hitbox.w,
        playerCollider->hitbox.h
    };

    // 3. Iterar sobre todos los enemigos
    for (auto& entity : world.getEntities()) {
        if (entity.get() == player || !entity->hasComponent<EnemyComponent>()) {
            continue;
        }
        
        if (entity->hasComponent<TransformComponent>() && entity->hasComponent<ColliderComponent>()) {
            auto enemyTransform = entity->getComponent<TransformComponent>();
            auto enemyCollider = entity->getComponent<ColliderComponent>();

            // 4. Crear el hitbox real del enemigo
            SDL_Rect enemyHitbox = {
                static_cast<int>(enemyTransform->position.x) + enemyCollider->hitbox.x,
                static_cast<int>(enemyTransform->position.y) + enemyCollider->hitbox.y,
                enemyCollider->hitbox.w,
                enemyCollider->hitbox.h
            };

            // 5. Comprobar colisión y emitir evento
            if (checkAABB(playerHitbox, enemyHitbox)) {
                world.emit(std::make_unique<DamageEvent>());
            }
        }
    }
}