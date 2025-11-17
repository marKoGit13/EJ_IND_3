// 📂 include/CollisionSystem.h (MODIFICADO)
#pragma once
#include "ISystem.h"
#include <SDL2/SDL.h>

/**
 * @class CollisionSystem
 * @brief Detecta colisiones AABB entre el jugador y los enemigos.
 * Emite un DamageEvent en caso de colisión.
 */
class CollisionSystem : public ISystem {
public:
    /**
     * @brief Constructor modificado.
     * @param isGameOverRef Referencia al estado de Game Over.
     */
    CollisionSystem(bool& isGameOverRef);
    
    /**
     * @brief Comprueba colisiones. No se ejecuta si mIsGameOver es true.
     */
    void update(World& world, float dt) override;

private:
    /**
     * @brief Comprueba si dos rectángulos (AABB) se superponen.
     */
    bool checkAABB(const SDL_Rect& a, const SDL_Rect& b);
    
    bool& mIsGameOver; // Referencia al estado
};