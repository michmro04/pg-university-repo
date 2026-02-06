# 🦍 Donkey Kong Clone (SDL2)

A classic arcade platformer game implemented in **C++ (C-style)** using the **SDL2** library. This project was developed as a "Programming Fundamentals" capstone project to demonstrate understanding of low-level game loops, memory management, and 2D rendering without game engines.

## 🕹️ Game Features
* **Custom Physics Engine**: Implemented gravity, jumping mechanics, and collision detection from scratch using coordinate geometry.
* **Sprite Animation**: Bitmap handling and rendering logic.
* **Level Design**: Hardcoded level layouts using coordinate definitions (demonstrating array/structure manipulation).
* **Game Loop**: Manual handling of frame timing and delta time (`SDL_GetTicks`).

## 🛠️ Tech Stack
* **Language**: C++ (Procedural style, heavy use of structs and pointers).
* **Library**: SDL 2.0.10 (Simple DirectMedia Layer) for windowing, rendering, and input.
* **Assets**: Custom 8-bit style BMP assets.

## 🎮 Controls
* **Arrows (⬅️ ➡️ ⬆️ ⬇️)**: Move character / Climb ladders.
* **SPACE**: Jump.
* **N**: New Game.
* **ESC**: Exit.
* **1, 2, 3**: Select Level.

## 🚀 How to Compile
The project includes the SDL2 headers locally for portability.
1.  Open the project in an IDE supporting C++ (e.g., Visual Studio, CLion) or use CLI.
2.  Link `SDL2.lib` and `SDL2main.lib`.
3.  Ensure `SDL2.dll` and all `.bmp` assets are in the same directory as the executable.

## 📸 Code Snippet (Collision Logic)
*An example of manual collision detection logic:*
```cpp
bool canMoveUp(struct ladder_tab ladder, struct Character* player) {
    for (int i = 0; i < LADDERS_COUNT; i++) {
        if (player->x <= ladder.x[i] + TOLERANCE && player->x >= ladder.x[i] - TOLERANCE) {
             // Logic checking vertical bounds...
             return true;
        }
    }
    return false;
}