// 📂 include/SpriteComponent.h (NUEVO)
#pragma once
#include "Component.h"
#include <string>

/**
 * @struct SpriteComponent
 * @brief Almacena la textura de SDL y el rectángulo de origen (srcRect).
 */
struct SpriteComponent : public Component {
    SDL_Texture* texture = nullptr;
    SDL_Rect srcRect;
    int width, height; // Dimensiones originales de la textura

    SpriteComponent(SDL_Texture* tex, int w, int h, int x = 0, int y = 0)
        : texture(tex), width(w), height(h) {
        srcRect = {x, y, w, h};
    }
    
    // NOTA: La textura NO es propiedad de este componente.
    // El 'Game' o un 'AssetManager' debe gestionar su destrucción.
};