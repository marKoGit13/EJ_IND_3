// 📂 include/HealthComponent.h (MODIFICADO)
// ¡Debemos QUITAR la lógica del 'update' de aquí!

#pragma once
#include "Component.h"

struct HealthComponent : public Component {
    int hp;
    int maxHp;
    float invincibilityTimer;

    HealthComponent(int h = 3); // Solo dejamos la declaración

    // Declaramos el update, pero la implementación va en el .cpp
    void update(float dt) override; 

    bool isInvincible() const;
};