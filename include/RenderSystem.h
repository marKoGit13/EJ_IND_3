// 📂 include/RenderSystem.h (MODIFICADO)
#pragma once
#include "ISystem.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

/**
 * @class RenderSystem
 * @brief Se encarga de toda la lógica de renderizado.
 * Dibuja el juego o la pantalla de Game Over.
 */
class RenderSystem : public ISystem {
public:
    /**
     * @brief Constructor modificado.
     * @param renderer El renderer principal de SDL.
     * @param font Fuente para la UI del juego.
     * @param gameOverFont Fuente para la pantalla de Game Over.
     * @param isGameOverRef Referencia al estado de Game Over.
     */
    RenderSystem(SDL_Renderer* renderer, TTF_Font* font, TTF_Font* gameOverFont, bool& isGameOverRef);
    ~RenderSystem(); 

    /**
     * @brief Dibuja la escena.
     * Muestra el juego o la pantalla de "Game Over" según el estado.
     */
    void update(World& world, float dt) override;

private:
    SDL_Renderer* mRenderer; 
    TTF_Font* mFont;         
    bool& mIsGameOver;       // Referencia al estado
    
    // Fuentes y Texturas de UI
    TTF_Font* mGameOverFont; 
    SDL_Texture* mTimeTexture = nullptr;
    SDL_Rect mTimeRect;
    SDL_Texture* mGameOverTexture = nullptr;
    SDL_Rect mGameOverRect;
    
    float mTotalTime = 0.0f;
    
    // Constantes (para que coincida con Game.cpp)
    const int SCREEN_WIDTH = 1024;
    const int SCREEN_HEIGHT = 768;
};