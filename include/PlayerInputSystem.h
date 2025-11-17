// 📂 include/PlayerInputSystem.h (MODIFICADO)
#pragma once
#include "ISystem.h"
#include <glm/vec2.hpp>

// Declaración anticipada
class TransformComponent;

/**
 * @class PlayerInputSystem
 * @brief Gestiona la entrada del teclado (WASD) para mover al jugador.
 * Modifica el TransformComponent del jugador (su velocidad).
 */
class PlayerInputSystem : public ISystem {
public:
    float playerSpeed; 

    /**
     * @brief Constructor modificado para aceptar el estado del juego.
     * @param isGameOverRef Referencia al booleano de estado de Game Over.
     * @param speed Velocidad de movimiento del jugador.
     */
    PlayerInputSystem(bool& isGameOverRef, float speed = 200.0f);

    /**
     * @brief Lee el estado del teclado y actualiza la velocidad del jugador.
     * Si mIsGameOver es true, detiene al jugador.
     */
    void update(World& world, float dt) override;

private:
    bool& mIsGameOver; // Referencia al estado
    TransformComponent* mPlayerTransform = nullptr;
};