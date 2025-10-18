# Snake Game v1.2

A classic Snake game implementation using OpenGL and FreeGLUT in C++. The snake moves around the screen, eating food to grow longer while avoiding collisions with walls and itself.

## Features

- **Classic Snake Gameplay**: Control a snake that grows as it eats food
- **Dynamic Difficulty**: Game speed increases as your score gets higher
- **Score Tracking**: Current score display and persistent high score storage
- **Collision Detection**: Game resets when snake hits walls or itself
- **Smooth Graphics**: OpenGL rendering with FreeGLUT
- **Pause Functionality**: Press ESC to pause/unpause the game

## Game Controls

- **Arrow Keys**: Control snake direction
  - ↑ Up Arrow: Move up
  - ↓ Down Arrow: Move down  
  - ← Left Arrow: Move left
  - → Right Arrow: Move right
- **ESC**: Pause/unpause the game

## Project Structure

### Core Classes

- **`Snake`**: Main snake entity with movement, collision detection, and growth logic
- **`Food`**: Regular food items that the snake can eat
- **`Fruits`**: Special timed food items (derived from Food class)
- **`Score`**: Score management with persistent high score storage
- **`Vector`**: 2D position and direction structure

### Key Files

- `main.cpp` - Main game loop, OpenGL setup, and input handling
- `Snake.cpp/.h` - Snake entity implementation
- `Food.cpp/.h` - Food and Fruits classes
- `Score.cpp/.h` - Score tracking and file I/O
- `Vector.cpp/.h` - 2D vector utility structure

## Requirements

### System Requirements
- **Operating System**: Windows (currently configured for Windows build)
- **Graphics**: OpenGL-compatible graphics card
- **Visual Studio**: 2010 or later (project files included)

### Dependencies
- **FreeGLUT**: OpenGL Utility Toolkit for window management and input
- **OpenGL**: For graphics rendering
- **Standard C++ Libraries**: For file I/O and basic functionality

## Building and Running

### Using Visual Studio (Recommended)
1. Open `Snake v1.2.vcxproj` in Visual Studio
2. Ensure FreeGLUT is properly installed and linked
3. Build the project (Debug or Release configuration)
4. Run the executable

### Manual Compilation
If compiling manually, ensure you link against:
- `freeglut.lib`
- `opengl32.lib` 
- `glu32.lib`

Example compilation command:
```bash
g++ -o snake main.cpp Snake.cpp Food.cpp Score.cpp Vector.cpp Fruits.cpp -lfreeglut -lopengl32 -lglu32
```

## Installation Notes

### FreeGLUT Setup
1. Download FreeGLUT from the official website
2. Extract and place in your development environment
3. Configure include and library paths in your IDE
4. Ensure `freeglut.dll` is accessible at runtime

## Gameplay Mechanics

- **Snake Movement**: Moves continuously in the current direction
- **Food Consumption**: Snake grows when eating food, score increases
- **Speed Increase**: Timer decreases by 10ms each food eaten (minimum 50ms)
- **Collision Reset**: Snake resets to starting position on collision
- **Score Persistence**: High scores are saved to `Score.dat` file

## Technical Details

- **Graphics**: OpenGL with orthographic projection
- **Window Size**: 780x600 pixels (resizable)
- **Rendering**: Double buffered for smooth animation
- **Timer-based**: Game loop uses glutTimerFunc for consistent timing
- **File I/O**: Binary file storage for high score persistence

## License

MIT License - See LICENSE file for details

## Author

Warren Clough

## Version History

- **v1.2**: Current version with enhanced features and stability

---

*Note: This project was originally developed for Windows using Visual Studio. For cross-platform compatibility, you may need to modify the Windows-specific includes and functions.*