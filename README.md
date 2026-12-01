# 8-Puzzle (Proyecto Final - Estructuras de Datos II)

Juego del 8-Puzzle en C++17 con **Raylib**, programación orientada a objetos y estructuras de datos propias (`MinHeap`, `TablaHash`). Usa el algoritmo **A\*** con la heurística de **distancia Manhattan**.

Tiene dos modos:

- **Manual:** el jugador mueve las fichas con clic, puede generar un tablero aleatorio, cambiar la meta y pedir una sugerencia calculada con A*. Hay dos niveles.
- **Inteligente:** se eligen el tablero de inicio y la meta, y el programa muestra paso a paso la solución que encuentra A*.

Las puntuaciones se guardan en `data/puntuaciones.txt` (alias, puntos acumulados y fecha) y el reporte las muestra de mayor a menor.

## Integrantes

- Guillermo Josue Cortez Salazar
- Hector Alfonso Dichi Sandoval

## Requisitos del sistema

- Windows 10 u 11 de 64 bits.
- Compilador `g++` con soporte de C++17 (MinGW-w64, por ejemplo w64devkit o WinLibs).
- Raylib 5.5, que ya viene en `third_party/raylib-5.5_win64_mingw-w64`.

## Compilar y ejecutar

- Con `g++` en el PATH, ejecutar `build.bat` desde la carpeta del proyecto: compila `8Puzzle.exe` y lo abre.
- En VS Codium, `Ctrl + Shift + B` corre la tarea de `.vscode/tasks.json`. La tarea usa `C:/w64devkit/bin/g++.exe`; si el compilador está en otra ruta, se cambia ahí.

El juego se abre desde la carpeta del proyecto, porque carga `assets/` y `data/` con rutas relativas. La carpeta `data/` se crea sola al guardar la primera puntuación.

## Estructura del proyecto

- `include/` y `src/`: clases del juego (`Tablero`, `Heuristica`, `MinHeap`, `TablaHash`, `SolucionadorAStar`, `GestorPuntuaciones`, `GestorRecursos`, `ModoJuego`, `ModoManual`, `ModoInteligente`, `Aplicacion`).
- `assets/images/` y `assets/sounds/`: imágenes y sonidos del juego.
- `data/`: archivo de puntuaciones.
- `third_party/`: Raylib 5.5.
