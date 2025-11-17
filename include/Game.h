// 📂 include/Game.h (NUEVO)
#pragma once

#include <SDL2/SDL.h>
#include <SDL2_i/SDL_image.h>
#include <SDL2_t/SDL_ttf.h>
#include <string>
#include <memory>
#include <map>
#include "World.h"

/**
 * @class Game
 * @brief Clase principal que encapsula toda la lógica del juego.
 * Es dueña de la ventana, el renderer, el mundo (ECS) y los assets.
 * Gestiona el bucle principal y los estados del juego.
 */
class Game {
public:
    Game();
    ~Game();

    /**
     * @brief Inicializa SDL, subsistemas, ventana, renderer, carga assets,
     * crea el mundo, añade sistemas y crea entidades iniciales.
     * @return 0 si tiene éxito, -1 si falla.
     */
    int initialize();

    /**
     * @brief Inicia el bucle principal del juego.
     */
    void run();

    /**
     * @brief Libera todos los recursos (SDL, assets, etc.).
     */
    void shutdown();

private:
    /**
     * @brief Procesa la entrada global (ej. cerrar ventana, ESC).
     */
    void processInput();

    /**
     * @brief Carga una textura desde un archivo.
     * @param id El nombre (clave) para guardar la textura.
     * @param path La ruta al archivo de imagen.
     * @return true si tuvo éxito, false si falló.
     */
    bool loadTexture(const std::string& id, const std::string& path);

    /**
     * @brief Carga una fuente TTF desde un archivo.
     * @param id El nombre (clave) para guardar la fuente.
     * @param path La ruta al archivo .ttf.
     * @param size El tamaño de la fuente.
     * @return true si tuvo éxito, false si falló.
     */
    bool loadFont(const std::string& id, const std::string& path, int size);


    // --- Miembros de SDL ---
    SDL_Window* mWindow = nullptr;
    SDL_Renderer* mRenderer = nullptr;

    // --- Gestor de Assets (simple) ---
    std::map<std::string, SDL_Texture*> mTextureMap;
    std::map<std::string, TTF_Font*> mFontMap;

    // --- Bucle y Estado del Juego ---
    bool mIsRunning = false;
    bool mIsGameOver = false; // El estado clave
    Uint64 mTicksLastFrame = 0; // Para calcular delta time

    // --- Mundo ECS ---
    std::unique_ptr<World> mWorld;
};