// 📂 include/ColliderComponent.h (NUEVO)
#pragma once
#include "Component.h"

/**
 * @struct ColliderComponent
 * @brief Define una caja de colisión (hitbox) rectangular para una entidad.
 */
struct ColliderComponent : public Component {
    SDL_Rect hitbox; // El rectángulo de colisión, relativo a la posición de la entidad

    ColliderComponent(int xOffset, int yOffset, int w, int h)
        : hitbox({xOffset, yOffset, w, h}) {}
};