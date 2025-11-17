// 📂 src/SpawnSystem.cpp (MODIFICADO)
#include "SpawnSystem.h"
#include "World.h"
#include "TransformComponent.h"
#include "EnemyComponent.h"
#include "HealthComponent.h"
#include "ColliderComponent.h"
#include "SpriteComponent.h"   // ¡Importante!
#include "PlayerComponent.h"   
#include "spdlog/spdlog.h"
#include <glm/glm.hpp>         
#include <glm/gtx/norm.hpp> // Para glm::length2
#include <fstream>             
#include <string>              
#include <random>              

// Constructor modificado
SpawnSystem::SpawnSystem(bool& isGameOverRef, SDL_Texture* enemyTexture, int screenWidth, int screenHeight)
    : mIsGameOver(isGameOverRef),
      mEnemyTexture(enemyTexture), // Guardamos la textura
      mSpawnTimer(0.0f), 
      mSpawnInterval(5.0f), // 5.0s por defecto
      mScreenWidth(screenWidth), 
      mScreenHeight(screenHeight) {
    
    // --- Cargar spawnInterval desde data.json ---
    std::ifstream f("data.json");
    if (f.is_open()) {
        std::string line;
        bool found = false;
        while (std::getline(f, line)) {
            std::size_t pos = line.find("\"spawnInterval\"");
            if (pos != std::string::npos) {
                std::size_t colonPos = line.find(':', pos);
                std::size_t valuePos = line.find_first_of("0123456789", colonPos);
                if (valuePos != std::string::npos) {
                    mSpawnInterval = std::stof(line.substr(valuePos));
                    spdlog::info("Spawn interval cargado de data.json: {}s", mSpawnInterval);
                    found = true;
                    break;
                }
            }
        }
        f.close();
        if (!found) {
            spdlog::warn("No se encontró 'spawnInterval' en data.json. Usando valor por defecto.");
        }
    } else {
        spdlog::warn("No se pudo abrir data.json. Usando valor por defecto de 5.0s");
    }
}


void SpawnSystem::update(World& world, float dt) {
    // No hacer nada si el juego ha terminado
    if (mIsGameOver) return;
    
    // --- 1. Lógica de IA de Persecución ---
    glm::vec2 playerPos = {mScreenWidth / 2.0f, mScreenHeight / 2.0f};
    
    // Encontrar la posición del jugador
    for (auto& entity : world.getEntities()) {
        if (entity->hasComponent<PlayerComponent>() && entity->hasComponent<TransformComponent>()) {
            playerPos = entity->getComponent<TransformComponent>()->position;
            break;
        }
    }

    // Actualizar la velocidad de todos los enemigos
    for (auto& entity : world.getEntities()) {
        if (entity->hasComponent<EnemyComponent>() && entity->hasComponent<TransformComponent>()) {
            auto transform = entity->getComponent<TransformComponent>();
            auto enemy = entity->getComponent<EnemyComponent>();

            glm::vec2 direction = playerPos - transform->position;
            
            // Usamos glm::length2 (más rápido) para evitar sqrt y división por cero
            if (glm::length2(direction) > 0.001f) { 
                direction = glm::normalize(direction);
            }
            
            transform->velocity = direction * enemy->speed;
        }
    }

    // --- 2. Lógica de Spawning ---
    mSpawnTimer += dt;
    if (mSpawnTimer >= mSpawnInterval) {
        mSpawnTimer = 0.0f; // Reiniciar temporizador
        spawnEnemy(world);
    }
}


void SpawnSystem::spawnEnemy(World& world) {
    spdlog::info("SpawnSystem: ¡Generando un nuevo enemigo!");

    // Configuración para spawn aleatorio
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> edge(0, 3);
    std::uniform_real_distribution<> distW(0.0, mScreenWidth);
    std::uniform_real_distribution<> distH(0.0, mScreenHeight);

    glm::vec2 spawnPos;
    
    // Obtenemos el tamaño del sprite para el spawn
    float spriteWidth = 32.0f; // Ancho por defecto
    float spriteHeight = 32.0f; // Alto por defecto
    if(mEnemyTexture) {
        int w, h;
        SDL_QueryTexture(mEnemyTexture, nullptr, nullptr, &w, &h);
        spriteWidth = static_cast<float>(w);
        spriteHeight = static_cast<float>(h);
    }

    // Aparecer en uno de los 4 bordes
    int edgeCase = edge(gen);
    switch (edgeCase) {
        case 0: spawnPos = { 0.0f, distH(gen) }; break; // Borde izquierdo
        case 1: spawnPos = { mScreenWidth - spriteWidth, distH(gen) }; break; // Borde derecho
        case 2: spawnPos = { distW(gen), 0.0f }; break; // Borde superior
        default: spawnPos = { distW(gen), mScreenHeight - spriteHeight }; break; // Borde inferior
    }

    // --- Crear la entidad Enemigo ---
    auto& enemy = world.createEntity();
    enemy.addComponent<TransformComponent>(spawnPos);
    enemy.addComponent<HealthComponent>(1); // Mueren de 1 golpe
    
    // Velocidad aleatoria
    std::uniform_real_distribution<> speedDist(50.0, 150.0);
    enemy.addComponent<EnemyComponent>(static_cast<float>(speedDist(gen)));
    
    // Añadir Sprite y Colisionador (¡MODIFICADO!)
    if (mEnemyTexture) {
        enemy.addComponent<SpriteComponent>(mEnemyTexture, (int)spriteWidth, (int)spriteHeight);
        enemy.addComponent<ColliderComponent>(0, 0, (int)spriteWidth, (int)spriteHeight); 
    } else {
        spdlog::warn("Enemigo creado SIN textura/colisionador.");
    }
}