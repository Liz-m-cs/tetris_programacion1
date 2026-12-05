# Tetris en C++ con SFML (Proyecto Final - Programacion I)

Proyecto orientado a objetos en C++ con interfaz grafica en **SFML 2.x**, disenado para cumplir con la rubrica de evaluacion:
- **P.O.O. y encapsulamiento:** Clases `Pieza`, `Tablero`, `GestorPuntajes`, `Juego` e `InterfazSFML` separadas en `.h` y `.cpp`.
- **Matrices y vectores:** Tablero `20x10` de enteros (`int`), matrices de tetrominos `4x4` con rotacion matematica y `std::vector` para el historial de puntajes.
- **Algoritmos recursivos e iterativos:**
  - `Tablero::limpiarLineasRecursivo(int fila)`: recorre y limpia filas llenas recursivamente.
  - `Tablero::calcularFilaFantasmaRecursivo(Pieza copia)`: calcula recursivamente la caida de la pieza fantasma.
- **Ordenamiento y busqueda:** `GestorPuntajes` implementa *Insertion Sort* descendente (Top 5) y busqueda lineal por jugador con persistencia en `puntajes.txt`.

## Como compilar en Windows (Code::Blocks / MinGW)

1. Descarga **SFML 2.6.x** (o 2.5.1) compatible con tu compilador MinGW (misma version GCC/arquitectura 32 o 64 bits que usa Code::Blocks/Dev-C++).
2. Descomprime SFML, por ejemplo en `C:\SFML`.
3. En **Code::Blocks**:
   - Crea un proyecto vacio o agrega todos los archivos de `include/` y `src/`.
   - Ve a **Project -> Build options -> Search directories**:
     - *Compiler*: agrega `C:\SFML\include` y la carpeta `include` del proyecto.
     - *Linker*: agrega `C:\SFML\lib`.
   - Ve a **Project -> Build options -> Linker settings -> Link libraries** y agrega en este orden:
     - `sfml-graphics`
     - `sfml-window`
     - `sfml-system`
4. Copia los archivos `.dll` de `C:\SFML\bin\` (`sfml-graphics-2.dll`, `sfml-window-2.dll`, `sfml-system-2.dll`) junto a tu ejecutable `.exe`.
5. Compila y ejecuta.

### Compilacion rapida desde consola MinGW (`g++`)

```bat
g++ -std=c++17 -Iinclude -IC:\SFML\include src\*.cpp -LC:\SFML\lib -lsfml-graphics -lsfml-window -lsfml-system -mwindows -o tetris.exe
```

## Controles

- **Flechas Izquierda / Derecha** (o `A` / `D`): Mover pieza
- **Flecha Abajo** (o `S`): Bajar pieza
- **Flecha Arriba** (o `W`): Rotar pieza (con *wall kick* basico)
- **Espacio**: Caida rapida (*Hard Drop*)
- **P**: Pausar / Reanudar
- **R**: Reiniciar partida
- **Esc**: Salir

## Subir a GitHub o GitLab

```bash
git init
git add .
git commit -m "Proyecto final Tetris en C++ con SFML"
git branch -M main
git remote add origin <URL_DE_TU_REPOSITORIO>
git push -u origin main
```
