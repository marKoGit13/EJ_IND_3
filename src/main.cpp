// 📂 src/main.cpp (NUEVO)
#include <iostream>
#include "Game.h"
#include "spdlog/spdlog.h"

int main(int argc, char* argv[]) {
    
    // Inicializar el logger
    spdlog::set_level(spdlog::level::info); // Muestra mensajes de info, warn y error
    spdlog::info("Iniciando aplicación...");

    // Usamos un bloque try-catch para atrapar errores fatales
    try {
        // Creamos el juego con un smart pointer
        auto game = std::make_unique<Game>();

        // Inicializar
        if (game->initialize() != 0) {
            spdlog::critical("Fallo fatal al inicializar el juego.");
            return -1;
        }

        // Correr
        game->run();

        // Cerrar
        game->shutdown();
    }
    catch (const std::exception& e) {
        spdlog::critical("Excepción fatal no controlada: {}", e.what());
        return -1;
    }
    catch (...) {
        spdlog::critical("Excepción fatal desconocida.");
        return -1;
    }

    spdlog::info("Aplicación cerrada limpiamente.");
    return 0;
}