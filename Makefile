# 📂 Makefile (FINAL - Estilo Explícito)

# --- Configuración del Compilador ---
# (Ruta completa y entre comillas para manejar espacios)
CXX = "C:/Users/USUARIO/OneDrive/Escritorio/VSCode-v3/w64devkit/bin/g++.exe"

# Opciones del Compilador
# -std=c++20: Habilita C++20
# -Wall: Habilita todas las advertencias
# -g:    ¡ELIMINADO! Este flag causaba el error --gdwarf-5
# -I:    Rutas a las carpetas 'include'
CXXFLAGS = -std=c++20 -Wall -I./include \
           -I./external/spdlog/include \
           -I./external/GLM/include \
           -I./external/SDL2/include \
           -I./external/SDL2_image/include \
           -I./external/SDL2_ttf/include \
           -I./external/SDL2/include/SDL2 \
           -I./external/SDL2_image/include/SDL2_i \
           -I./external/SDL2_ttf/include/SDL2_t

# --- Opciones del Enlazador (Linker) ---
# -L: Rutas a las carpetas 'lib'
LDFLAGS = -L./external/SDL2/lib -L./external/SDL2_image/lib -L./external/SDL2_ttf/lib

# -l: Librerías a enlazar
# (Añadimos las librerías de sistema que tu Makefile de ejemplo tenía, son necesarias para SDL2 en MinGW)
LIBS = -lmingw32 -lSDL2main -lSDL2 -lSDL2_image -lSDL2_ttf \
       -lwinmm -limm32 -lversion -lole32 -loleaut32 \
       -lsetupapi -lshell32 -luser32 -lgdi32 -luuid


# --- Regla Principal ---
# Compila todos los .cpp y luego enlaza y copia las DLLs
all: build_main build_game build_world \
	 build_component build_entity build_transformcomponent build_spritecomponent build_collidercomponent build_healthcomponent \
	 build_playercomponent build_enemycomponent \
	 build_playerinputsystem build_movementsystem build_collisionsystem build_damagesystem build_spawnsystem build_rendersystem \
	 link copy_dlls
	@echo "----------------------------------------"
	@echo "¡PROYECTO COMPILADO EXITOSAMENTE!"
	@echo "----------------------------------------"


# --- Reglas de Compilación Individual (.cpp -> .o) ---
# (Usan $(CXX) y $(CXXFLAGS) para que apunten a tu compilador y flags correctos)

# --- Núcleo ---
build_main:
	@echo "Compilando main.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/main.cpp $(CXXFLAGS) -o ./build/main.o

build_game:
	@echo "Compilando Game.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/Game.cpp $(CXXFLAGS) -o ./build/Game.o

build_world:
	@echo "Compilando World.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/World.cpp $(CXXFLAGS) -o ./build/World.o

# --- Componentes Base ---
build_component:
	@echo "Compilando Component.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/Component.cpp $(CXXFLAGS) -o ./build/Component.o

build_entity:
	@echo "Compilando Entity.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/Entity.cpp $(CXXFLAGS) -o ./build/Entity.o

build_transformcomponent:
	@echo "Compilando TransformComponent.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/TransformComponent.cpp $(CXXFLAGS) -o ./build/TransformComponent.o

build_spritecomponent:
	@echo "Compilando SpriteComponent.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/SpriteComponent.cpp $(CXXFLAGS) -o ./build/SpriteComponent.o

build_collidercomponent:
	@echo "Compilando ColliderComponent.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/ColliderComponent.cpp $(CXXFLAGS) -o ./build/ColliderComponent.o

# --- Componentes del Ejercicio 3 ---
build_healthcomponent:
	@echo "Compilando HealthComponent.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/HealthComponent.cpp $(CXXFLAGS) -o ./build/HealthComponent.o

build_playercomponent:
	@echo "Compilando PlayerComponent.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/PlayerComponent.cpp $(CXXFLAGS) -o ./build/PlayerComponent.o

build_enemycomponent:
	@echo "Compilando EnemyComponent.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/EnemyComponent.cpp $(CXXFLAGS) -o ./build/EnemyComponent.o


# --- Sistemas del Ejercicio 3 ---
build_playerinputsystem:
	@echo "Compilando PlayerInputSystem.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/PlayerInputSystem.cpp $(CXXFLAGS) -o ./build/PlayerInputSystem.o

build_movementsystem:
	@echo "Compilando MovementSystem.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/MovementSystem.cpp $(CXXFLAGS) -o ./build/MovementSystem.o

build_collisionsystem:
	@echo "Compilando CollisionSystem.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/CollisionSystem.cpp $(CXXFLAGS) -o ./build/CollisionSystem.o

build_damagesystem:
	@echo "Compilando DamageSystem.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/DamageSystem.cpp $(CXXFLAGS) -o ./build/DamageSystem.o

build_spawnsystem:
	@echo "Compilando SpawnSystem.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/SpawnSystem.cpp $(CXXFLAGS) -o ./build/SpawnSystem.o

build_rendersystem:
	@echo "Compilando RenderSystem.cpp..."
	@mkdir -p build
	$(CXX) -c ./src/RenderSystem.cpp $(CXXFLAGS) -o ./build/RenderSystem.o


# --- Regla de Enlazado ---
# (Une todos los .o en el .exe final)
link:
	@echo "Enlazando todos los archivos objeto..."
	@mkdir -p build
	$(CXX) ./build/main.o ./build/Game.o ./build/World.o \
		   ./build/Component.o ./build/Entity.o ./build/TransformComponent.o ./build/SpriteComponent.o ./build/ColliderComponent.o ./build/HealthComponent.o \
		   ./build/PlayerComponent.o ./build/EnemyComponent.o \
		   ./build/PlayerInputSystem.o ./build/MovementSystem.o ./build/CollisionSystem.o ./build/DamageSystem.o ./build/SpawnSystem.o ./build/RenderSystem.o \
		   $(LDFLAGS) $(LIBS) \
		   -o ./build/juego.exe

# --- Regla de Copia de DLLs ---
copy_dlls:
	@echo "Copiando DLLs necesarias..."
	cp ./external/SDL2/bin/SDL2.dll ./build
	cp ./external/SDL2_image/bin/SDL2_image.dll ./build
	cp ./external/SDL2_ttf/bin/SDL2_ttf.dll ./build

# --- Reglas de Utilidad ---
run:
	@echo "Ejecutando el programa..."
	./build/juego.exe

clean:
	@echo "Limpiando la carpeta de compilacion..."
	rm -rf ./build/*.o
	rm -rf ./build/*.exe
	rm -rf ./build/*.dll