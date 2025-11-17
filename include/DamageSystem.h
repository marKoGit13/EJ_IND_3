// 📂 include/DamageSystem.h (COMPLETO)
#pragma once
#include "ISystem.h"
#include <memory> 

/**
 * @class DamageSystem
 * @brief Reacciona a los DamageEvents.
 * Reduce la vida (HP) del jugador y gestiona la invencibilidad.
 * Establece el estado de Game Over si el HP llega a 0.
 */
class DamageSystem : public ISystem {
public:
    /**
     * @param isGameOverRef Referencia al booleano de estado de Game Over.
     */
    DamageSystem(bool& isGameOverRef);

    /**
     * @brief Procesa la cola de eventos en busca de DamageEvents.
     */
    void update(World& world, float dt) override;

private:
    bool& mIsGameOver; // Referencia al estado
};