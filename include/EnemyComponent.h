// 📂 include/EnemyComponent.h (NUEVO - PREGUNTA 1)
#pragma once
#include "Component.h"

/**
 * @struct EnemyComponent
 * @brief Componente para marcar entidades como enemigos y definir su velocidad.
 */
struct EnemyComponent : public Component {
    float speed; // Velocidad de persecución

    EnemyComponent(float s = 100.0f) : speed(s) {}
};