// 📂 src/World.cpp (NUEVO - Incluye PREGUNTA 1)
#include "World.h"
#include <algorithm> // Para std::remove_if
#include "spdlog/spdlog.h"

/**
 * @brief Actualiza todos los sistemas y luego todas las entidades.
 */
void World::update(float dt) {
    // 1. Actualizar todos los sistemas (lógica del juego)
    for (auto& system : mSystems) {
        system->update(*this, dt);
    }

    // 2. Actualizar todos los componentes de las entidades
    for (auto& entity : mEntities) {
        if (entity->isActive()) {
            entity->update(dt);
        }
    }
}

/**
 * @brief Renderiza todas las entidades activas.
 */
void World::render(SDL_Renderer* renderer) {
    for (auto& entity : mEntities) {
        if (entity->isActive()) {
            entity->render(renderer);
        }
    }
}

/**
 * @brief Limpia el vector de entidades, eliminando las que no están activas.
 */
void World::refresh() {
    mEntities.erase(
        std::remove_if(mEntities.begin(), mEntities.end(),
            [](const std::unique_ptr<Entity>& e) { 
                return !e->isActive(); 
            }),
        mEntities.end()
    );
}

// --- Implementación de la Pregunta 1 ---

/**
 * @brief Añade un sistema a la lista de sistemas.
 */
void World::addSystem(std::unique_ptr<ISystem> system) {
    mSystems.push_back(std::move(system));
    spdlog::info("System added");
}

/**
 * @brief Crea una nueva entidad, la añade al mundo y devuelve una referencia.
 */
Entity& World::createEntity() {
    auto entity = std::make_unique<Entity>(this);
    Entity& ref = *entity; 
    mEntities.push_back(std::move(entity));
    spdlog::info("Entity created");
    return ref; 
}

/**
 * @brief Coloca un evento en la cola.
 */
void World::emit(std::unique_ptr<Event> event) {
    mEventQueue.push(std::move(event)); 
}

/**
 * @brief Extrae un evento de la cola.
 */
bool World::poll(std::unique_ptr<Event>& outEvent) {
    if (mEventQueue.empty()) {
        return false; 
    }
    outEvent = std::move(mEventQueue.front()); 
    mEventQueue.pop();
    return true; 
}

/**
 * @brief Devuelve una referencia al vector de entidades.
 */
std::vector<std::unique_ptr<Entity>>& World::getEntities() {
    return mEntities;
}