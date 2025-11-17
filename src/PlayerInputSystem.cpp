// 📂 src/PlayerInputSystem.cpp (MODIFICADO)
#include "PlayerInputSystem.h"
#include "World.h"
#include "TransformComponent.h"
#include "PlayerComponent.h"
#include <SDL2/SDL.h>

// Constructor modificado
PlayerInputSystem::PlayerInputSystem(bool& isGameOverRef, float speed) 
    : playerSpeed(speed), mIsGameOver(isGameOverRef), mPlayerTransform(nullptr) {}

void PlayerInputSystem::update(World& world, float dt) {
    // 1. Buscar al jugador si aún no lo tenemos
    if (mPlayerTransform == nullptr) {
        for (auto& entity : world.getEntities()) {
            if (entity->hasComponent<PlayerComponent>()) {
                mPlayerTransform = entity->getComponent<TransformComponent>();
                break; // Encontramos al jugador
            }
        }
    }

    // 2. Comprobar si el juego ha terminado
    if (mIsGameOver) {
        if (mPlayerTransform) {
            // Forzar velocidad a 0 si el juego terminó
            mPlayerTransform->velocity = {0.0f, 0.0f};
        }
        return; // No procesar input
    }
    
    // Si no hay jugador, no hacer nada
    if (mPlayerTransform == nullptr) {
        return; 
    }

    // 3. Leer el estado de las teclas
    const Uint8* keyboardState = SDL_GetKeyboardState(nullptr);

    // 4. Reiniciar la velocidad
    mPlayerTransform->velocity = {0.0f, 0.0f};

    // 5. Establecer la velocidad basada en las teclas
    if (keyboardState[SDL_SCANCODE_W]) {
        mPlayerTransform->velocity.y = -playerSpeed;
    }
    if (keyboardState[SDL_SCANCODE_S]) {
        mPlayerTransform->velocity.y = playerSpeed;
    }
    if (keyboardState[SDL_SCANCODE_A]) {
        mPlayerTransform->velocity.x = -playerSpeed;
    }
    if (keyboardState[SDL_SCANCODE_D]) {
        mPlayerTransform->velocity.x = playerSpeed;
    }
}