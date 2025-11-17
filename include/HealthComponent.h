// 📂 include/HealthComponent.h (NUEVO - PREGUNTA 1)
#pragma once
#include "Component.h"

/**
 * @struct HealthComponent
 * @brief Almacena la vida (HP) de una entidad y gestiona la invencibilidad.
 */
struct HealthComponent : public Component {
    int hp;
    int maxHp;
    float invincibilityTimer; // Temporizador para evitar daño múltiple

    HealthComponent(int h = 3)
        : hp(h), maxHp(h), invincibilityTimer(0.0f) {}

    /**
     * @brief Actualiza el temporizador de invencibilidad.
     */
    void update(float dt) override {
        if (invincibilityTimer > 0.0f) {
            invincibilityTimer -= dt;
            if (invincibilityTimer < 0.0f) {
                invincibilityTimer = 0.0f;
            }
        }
    }

    bool isInvincible() const {
        return invincibilityTimer > 0.0f;
    }
};