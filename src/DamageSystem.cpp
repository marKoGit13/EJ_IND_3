// 📂 src/DamageSystem.cpp (COMPLETO)
#include "DamageSystem.h"
#include "World.h"
#include "PlayerComponent.h"
#include "HealthComponent.h"
#include "spdlog/spdlog.h"

DamageSystem::DamageSystem(bool& isGameOverRef) 
    : mIsGameOver(isGameOverRef) {}

void DamageSystem::update(World& world, float dt) {
    std::unique_ptr<Event> event;
    while (world.poll(event)) {
        
        // 1. Solo nos interesan los eventos de Daño
        if (event->getType() == EventType::Damage) {
            
            // Si el juego TERMINÓ en este mismo frame, no procesar más daño
            if (mIsGameOver) continue; 

            // 2. Encontrar al jugador
            for (auto& entity : world.getEntities()) {
                if (entity->hasComponent<PlayerComponent>() && entity->hasComponent<HealthComponent>()) {
                    auto health = entity->getComponent<HealthComponent>();

                    // 3. Comprobar si es invencible
                    if (health->isInvincible()) {
                        spdlog::info("DamageSystem: Jugador golpeado, pero invencible.");
                        continue; // Saltar este evento, no aplicar daño
                    }

                    // 4. Aplicar daño
                    spdlog::info("DamageSystem: Jugador ha recibido 1 de daño!");
                    health->hp -= 1;
                    health->invincibilityTimer = 1.5f; // 1.5s de invencibilidad

                    // 5. Comprobar si el jugador ha muerto
                    if (health->hp <= 0) {
                        spdlog::info("DamageSystem: HP del jugador a 0. GAME OVER.");
                        mIsGameOver = true; // ¡Termina el juego!
                    }
                    
                    break; // Dejamos de buscar al jugador
                }
            }
        }
    }
}