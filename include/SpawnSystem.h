// 📂 include/SpawnSystem.h (MODIFICADO)
#pragma once
#include "ISystem.h"
#include <SDL2/SDL.h> // Para SDL_Texture

/**
 * @class SpawnSystem
 * @brief Se encarga de:
 * 1. Hacer aparecer enemigos (spawning) en intervalos.
 * 2. Controlar la IA de los enemigos (perseguir al jugador).
 */
class SpawnSystem : public ISystem {
public:
    /**
     * @brief Constructor modificado.
     * @param isGameOverRef Referencia al estado de Game Over.
     * @param enemyTexture Puntero a la textura del enemigo (cargada por Game).
     * @param screenWidth Ancho de pantalla.
     * @param screenHeight Alto de pantalla.
     */
    SpawnSystem(bool& isGameOverRef, SDL_Texture* enemyTexture, int screenWidth, int screenHeight);

    /**
     * @brief Actualiza la IA y la lógica de spawn.
     * No se ejecuta si mIsGameOver es true.
     */
    void update(World& world, float dt) override;

private:
    /**
     * @brief Crea una nueva entidad de enemigo en una posición aleatoria.
     */
    void spawnEnemy(World& world);

    bool& mIsGameOver;      // Referencia al estado
    SDL_Texture* mEnemyTexture; // Puntero no propietario a la textura
    float mSpawnTimer;      
    float mSpawnInterval;   
    int mScreenWidth;
    int mScreenHeight;
};