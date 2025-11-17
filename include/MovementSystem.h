// 📂 include/MovementSystem.h (MODIFICADO)
#pragma once
#include "ISystem.h"

/**
 * @class MovementSystem
 * @brief Actualiza la posición de todas las entidades (position += velocity * dt).
 * También mantiene a las entidades dentro de los límites de la pantalla.
 */
class MovementSystem : public ISystem {
public:
    int screenWidth;
    int screenHeight;

    /**
     * @brief Constructor modificado.
     * @param isGameOverRef Referencia al estado de Game Over.
     * @param w Ancho de la pantalla.
     * @param h Alto de la pantalla.
     */
    MovementSystem(bool& isGameOverRef, int w, int h);

    /**
     * @brief Itera sobre todas las entidades y actualiza sus posiciones.
     * No se ejecuta si mIsGameOver es true.
     */
    void update(World& world, float dt) override;

private:
    bool& mIsGameOver; // Referencia al estado
};