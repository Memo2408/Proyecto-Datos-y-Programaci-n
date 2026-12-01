@echo off
echo Compilando 8-Puzzle con Raylib...
g++ -std=c++17 -O2 -Wall -Iinclude -Ithird_party/raylib-5.5_win64_mingw-w64/include ^
    src/main.cpp ^
    src/Tablero.cpp ^
    src/Heuristica.cpp ^
    src/SolucionadorAStar.cpp ^
    src/GestorPuntuaciones.cpp ^
    src/GestorRecursos.cpp ^
    src/ModoManual.cpp ^
    src/ModoInteligente.cpp ^
    src/Aplicacion.cpp ^
    -o 8Puzzle.exe ^
    -Lthird_party/raylib-5.5_win64_mingw-w64/lib ^
    -lraylib -lopengl32 -lgdi32 -lwinmm

if %errorlevel% neq 0 (
    echo Error al compilar.
    pause
    exit /b %errorlevel%
)
echo Compilacion exitosa: 8Puzzle.exe
echo Ejecutando...
8Puzzle.exe
