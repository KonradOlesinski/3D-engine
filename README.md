# 3D Engine

[English](#english-version) | [Polski](#wersja-polska)

---

## English Version

Lightweight 3D rendering and scene engine built with:

- Rendering API: `OpenGL`
- Language: `C++17`
- Windowing and input: `GLFW`
- 3D math: `GLM`

`GLFW` handles window management and input, while scene rendering is performed via `OpenGL`.

### Implemented Features

- `Engine` core class
- Window, resolution, fullscreen mode, and projection configuration
- Main application loop with frame rate limit
- Keyboard and mouse input handling
- Clear color buffer support
- Switching between `perspective` and `orthographic` projections
- `Observer` class for camera / viewer configuration
- `GameObject` hierarchy with 3D transforms (`Transform`) and scene entities
- `CubeObject`, `PyramidObject`, `SphereObject`, and controllable `Player`
- Configurable Phong lighting model in the OpenGL fixed pipeline
- Switching shading mode (`GL_FLAT` / `GL_SMOOTH`)
- Spotlight mode support
- Demo scene showcasing object hierarchy, transforms, player movement, and lighting

### Demo Controls

- `ESC` - quit application
- `P` - toggle projection mode
- `LMB + mouse move` - orbit camera
- `Mouse wheel` - zoom in / out
- `W/A/S/D` - move player
- `TAB` - switch camera focus between player and scene center
- `L` - switch light type (`directional`, `point`, `spotlight`)
- `1` - flat shading (`GL_FLAT`)
- `2` - smooth shading (`GL_SMOOTH`)

### Building

Local requirements:

- `CMake`
- C++17 compiler
- `GLFW`
- `GLM`
- OpenGL system libraries

Example build configuration:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

If temporary build files in the project directory are blocked by the local environment, you can build inside `%TEMP%`:

```powershell
cmake -S . -B "$env:TEMP\3DEngine-build" -G "MinGW Makefiles"
cmake --build "$env:TEMP\3DEngine-build"
```

### Project Structure

- `include/Engine.hpp` - core engine class
- `include/Observer.hpp` - camera / observer representation
- `include/Lighting.hpp` - materials, light types, and shading settings
- `include/GameObject.hpp` - scene object hierarchy and player
- `include/Transform.hpp` - translation, rotation, and scaling
- `include/PrimitiveRenderer.hpp` - helper rendering for basic primitives
- `src/Engine.cpp` - engine implementation
- `src/Observer.cpp` - camera implementation
- `src/Lighting.cpp` - lighting and material setup
- `src/GameObject.cpp` - object hierarchy implementation
- `src/PrimitiveRenderer.cpp` - primitive geometry rendering
- `src/main.cpp` - demo scene

---

## Wersja polska

Lekki silnik renderowania 3D i obsługi sceny zbudowany w oparciu o:

- API renderujące: `OpenGL`
- Język: `C++17`
- System okienkowy i wejście: `GLFW`
- Matematyka 3D: `GLM`

`GLFW` odpowiada za obsługę okna i wejścia, natomiast samo renderowanie sceny realizowane jest przez `OpenGL`.

### Zaimplementowane funkcje

- główna klasa `Engine`
- konfiguracja okna, rozdzielczości, trybu pełnoekranowego i rzutowania
- główna pętla aplikacji z limitem FPS
- obsługa klawiatury i myszy
- czyszczenie bufora zadanym kolorem
- przełączanie rzutowania `perspective` / `orthographic`
- klasa `Observer` do konfiguracji obserwatora / kamery
- hierarchia `GameObject` z transformacjami 3D (`Transform`) i obiektami sceny
- obiekty `CubeObject`, `PyramidObject`, `SphereObject` oraz sterowany `Player`
- konfigurowalny model oświetlenia Phonga w potoku stałym OpenGL
- przełączanie trybu cieniowania `GL_FLAT` / `GL_SMOOTH`
- obsługa trybu światła stożkowego
- scena demonstracyjna prezentująca hierarchię obiektów, transformacje, ruch gracza i oświetlenie

### Sterowanie w scenie demo

- `ESC` - zamknięcie aplikacji
- `P` - zmiana trybu rzutowania
- `LPM + ruch myszy` - orbitowanie kamerą
- `rolka myszy` - przybliżenie / oddalenie kamery
- `W/A/S/D` - ruch gracza
- `TAB` - przełączenie fokusu kamery między graczem a centrum sceny
- `L` - zmiana typu światła (`directional`, `point`, `spotlight`)
- `1` - cieniowanie płaskie (`GL_FLAT`)
- `2` - cieniowanie gładkie (`GL_SMOOTH`)

### Budowanie

Wymagania lokalne:

- `CMake`
- kompilator C++17
- `GLFW`
- `GLM`
- biblioteki systemowe OpenGL

Przykładowa konfiguracja budowania:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

Jeśli lokalne środowisko blokuje zapis plików tymczasowych w katalogu projektu, można zbudować projekt w katalogu `%TEMP%`:

```powershell
cmake -S . -B "$env:TEMP\3DEngine-build" -G "MinGW Makefiles"
cmake --build "$env:TEMP\3DEngine-build"
```

### Struktura projektu

- `include/Engine.hpp` - główna klasa silnika
- `include/Observer.hpp` - reprezentacja obserwatora / kamery
- `include/Lighting.hpp` - materiały, typy świateł i ustawienia cieniowania
- `include/GameObject.hpp` - hierarchia obiektów sceny i gracz
- `include/Transform.hpp` - translacja, rotacja i skalowanie obiektów
- `include/PrimitiveRenderer.hpp` - pomocnicze rysowanie prostych brył
- `src/Engine.cpp` - implementacja silnika
- `src/Observer.cpp` - implementacja obserwatora
- `src/Lighting.cpp` - konfiguracja oświetlenia i materiałów
- `src/GameObject.cpp` - implementacja hierarchii obiektów
- `src/PrimitiveRenderer.cpp` - implementacja brył
- `src/main.cpp` - scena demonstracyjna