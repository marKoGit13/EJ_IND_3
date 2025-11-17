// 📂 src/MovementSystem.cpp (MODIFICADO)
#include "MovementSystem.h"
#include "World.h"
#include "TransformComponent.h"
#include "SpriteComponent.h" 
#include <algorithm> // Para std::max y std::min

// Constructor modificado
MovementSystem::MovementSystem(bool& isGameOverRef, int w, int h) 
    : screenWidth(w), screenHeight(h), mIsGameOver(isGameOverRef) {}

void MovementSystem::update(World& world, float dt) {
    // No mover nada si el juego ha terminado
    if (mIsGameOver) return;

    for (auto& entity : world.getEntities()) {
        // Solo nos importan las entidades que pueden moverse
        if (!entity->hasComponent<TransformComponent>()) {
            continue;
        }

        auto transform = entity->getComponent<TransformComponent>();

        // 1. Actualizar la posición
        transform->position += transform->velocity * dt;

        // 2. Mantener la entidad dentro de los límites
        
        int w = 0, h = 0;
        if (entity->hasComponent<SpriteComponent>()) {
            auto sprite = entity->getComponent<SpriteComponent>();
            w = static_cast<int>(sprite->width * transform->scale.x);
            h = static_cast<int>(sprite->height * transform->scale.y);
        }

        // Fijar la posición en X
        transform->position.x = std::max(0.0f, transform->position.x);
        transform->position.x = std::min(transform->position.x, static_cast<float>(screenWidth - w));

        // Fijar la posición en Y
        transform->position.y = std::max(0.0f, transform->position.y);
        transform->position.y = std::min(transform->position.y, static_cast<float>(screenHeight - h));
    }
}