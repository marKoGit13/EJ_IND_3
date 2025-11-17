// 📂 include/World.h (NUEVO - Incluye PREGUNTA 1)
#pragma once
#include <vector>
#include <memory>       // Para std::unique_ptr
#include <queue>        // Para la cola de eventos
#include <SDL2/SDL.h>
#include "Entity.h"
#include "Event.h"
#include "ISystem.h"

/**
 * @class World
 * @brief Contenedor principal del juego. Posee entidades y sistemas.
 * Gestiona el bus de eventos.
 */
class World {
public:
    World() = default;
    ~World() = default; // Los smart pointers se limpian solos

    // Deshabilitamos copia y asignación
    World(const World&) = delete;
    World& operator=(const World&) = delete;

    // Funciones principales del bucle
    void update(float dt);
    void render(SDL_Renderer* renderer);
    
    /**
     * @brief Elimina entidades marcadas como 'destroyed'.
     */
    void refresh();

    // --- Funciones de la Pregunta 1 ---
    
    /**
     * @brief Fábrica para crear nuevas entidades.
     * @return Una referencia a la entidad recién creada.
     */
    Entity& createEntity(); 

    /**
     * @brief Añade un evento a la cola (bus de eventos).
     * @param event Puntero inteligente al evento a emitir.
     */
    void emit(std::unique_ptr<Event> event);
    
    /**
     * @brief Saca un evento de la cola (bus de eventos).
     * @param outEvent Referencia a un unique_ptr que recibirá el evento.
     * @return true si un evento fue extraído, false si la cola estaba vacía.
     */
    bool poll(std::unique_ptr<Event>& outEvent);

    /**
     * @brief Añade un sistema al bucle de actualización del mundo.
     * @param system Puntero inteligente al sistema a añadir.
     */
    void addSystem(std::unique_ptr<ISystem> system);
    
    // --- Funciones auxiliares ---
    
    /**
     * @brief Obtiene la lista de todas las entidades.
     */
    std::vector<std::unique_ptr<Entity>>& getEntities();

private:
    // Vector de punteros inteligentes que posee todas las entidades
    std::vector<std::unique_ptr<Entity>> mEntities;
    
    // --- Miembros de la Pregunta 1 ---
    
    // Cola para el bus de eventos
    std::queue<std::unique_ptr<Event>> mEventQueue; 

    // Lista de todos los sistemas
    std::vector<std::unique_ptr<ISystem>> mSystems; 
};