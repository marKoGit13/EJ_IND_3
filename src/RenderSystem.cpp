// 📂 src/RenderSystem.cpp (MODIFICADO Y CORREGIDO)
#include "RenderSystem.h"
#include "World.h"
#include "TransformComponent.h"
#include "SpriteComponent.h"
#include "HealthComponent.h" 
#include "spdlog/spdlog.h"
#include <string>
#include <iomanip> // Para std::setprecision
#include <sstream> // Para std::stringstream

// Constructor modificado
RenderSystem::RenderSystem(SDL_Renderer* renderer, TTF_Font* font, TTF_Font* gameOverFont, bool& isGameOverRef)
    : mRenderer(renderer), 
      mFont(font),
      mGameOverFont(gameOverFont),
      mIsGameOver(isGameOverRef),
      mTotalTime(0.0f) { // Inicializamos el tiempo

    if (mRenderer == nullptr) spdlog::error("RenderSystem: SDL_Renderer es nulo");
    if (mFont == nullptr) spdlog::error("RenderSystem: TTF_Font (main) es nulo");
    if (mGameOverFont == nullptr) spdlog::error("RenderSystem: TTF_Font (game over) es nulo");
    
    mTimeRect = { 10, 10, 0, 0 }; // Posición UI
}

RenderSystem::~RenderSystem() {
    // Liberamos ambas texturas de UI
    if (mTimeTexture) {
        SDL_DestroyTexture(mTimeTexture);
    }
    if (mGameOverTexture) {
        SDL_DestroyTexture(mGameOverTexture);
    }
}

void RenderSystem::update(World& world, float dt) {
    // Acumulamos el tiempo total (incluso en Game Over)
    mTotalTime += dt;

    // --- 1. Limpiar la pantalla ---
    if (mIsGameOver) {
        SDL_SetRenderDrawColor(mRenderer, 0, 0, 0, 255); // Fondo Negro
    } else {
        SDL_SetRenderDrawColor(mRenderer, 20, 20, 30, 255); // Fondo azul oscuro
    }
    SDL_RenderClear(mRenderer);

    // --- 2. Lógica de dibujado principal ---
    if (mIsGameOver) {
        // --- PANTALLA DE GAME OVER ---
        
        // (Re)crear la textura del tiempo solo una vez, cuando recién se activa
        if (mGameOverTexture == nullptr) { 
            std::stringstream timeStream;
            // Usamos mTotalTime - dt para mostrar el tiempo exacto en que murió
            timeStream << "Tiempo final: " << std::fixed << std::setprecision(2) << (mTotalTime - dt);
            std::string timeText = timeStream.str();

            SDL_Color white = {255, 255, 255, 255};
            SDL_Surface* surface = TTF_RenderText_Blended(mGameOverFont, timeText.c_str(), white);
            
            if (surface) {
                mGameOverTexture = SDL_CreateTextureFromSurface(mRenderer, surface);
                // Centrar el texto
                mGameOverRect.w = surface->w;
                mGameOverRect.h = surface->h;
                mGameOverRect.x = (SCREEN_WIDTH - surface->w) / 2;
                mGameOverRect.y = (SCREEN_HEIGHT - surface->h) / 2;
                
                SDL_FreeSurface(surface); // ¡Corregido!
            } else {
                spdlog::error("No se pudo crear la superficie de texto de Game Over: {}", TTF_GetError());
            }
        }
        
        // Dibujar el tiempo final
        if (mGameOverTexture) {
            SDL_FRect dest = { (float)mGameOverRect.x, (float)mGameOverRect.y, (float)mGameOverRect.w, (float)mGameOverRect.h };
            SDL_RenderCopyF(mRenderer, mGameOverTexture, nullptr, &dest);
        }

    } else {
        // --- PANTALLA DE JUEGO ---
        
        // 2a. Dibujar todas las entidades (Sprites)
        for (auto& entity : world.getEntities()) {
            if (!entity->hasComponent<SpriteComponent>() || !entity->hasComponent<TransformComponent>()) {
                continue;
            }

            auto sprite = entity->getComponent<SpriteComponent>();
            auto transform = entity->getComponent<TransformComponent>();

            // Parpadeo de invencibilidad
            if (entity->hasComponent<HealthComponent>() && entity->getComponent<HealthComponent>()->isInvincible()) {
                // Parpadea 10 veces por segundo
                if (static_cast<int>(mTotalTime * 10.0f) % 2 == 0) continue;
            }

            SDL_FRect destRect = {
                transform->position.x,
                transform->position.y,
                static_cast<float>(sprite->width) * transform->scale.x,
                static_cast<float>(sprite->height) * transform->scale.y
            };
            SDL_RenderCopyF(mRenderer, sprite->texture, &sprite->srcRect, &destRect);
        }

        // 2b. Dibujar la UI (Tiempo transcurrido)
        std::stringstream timeStream;
        timeStream << "Tiempo: " << std::fixed << std::setprecision(2) << mTotalTime;
        std::string timeText = timeStream.str();

        SDL_Color white = {255, 255, 255, 255};
        SDL_Surface* timeSurface = TTF_RenderText_Blended(mFont, timeText.c_str(), white);
        
        if (timeSurface) {
            if (mTimeTexture) SDL_DestroyTexture(mTimeTexture); // Limpiar textura anterior
            mTimeTexture = SDL_CreateTextureFromSurface(mRenderer, timeSurface);
            mTimeRect.w = timeSurface->w;
            mTimeRect.h = timeSurface->h;
            
            SDL_FreeSurface(timeSurface); // ¡Corregido!

            SDL_FRect timeDestRect = { (float)mTimeRect.x, (float)mTimeRect.y, (float)mTimeRect.w, (float)mTimeRect.h };
            SDL_RenderCopyF(mRenderer, mTimeTexture, nullptr, &timeDestRect);
        } else {
            spdlog::error("No se pudo crear la superficie de texto de tiempo: {}", TTF_GetError());
        }
    }

    // --- 3. Presentar el frame ---
    SDL_RenderPresent(mRenderer);
}