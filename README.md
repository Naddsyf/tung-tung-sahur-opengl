# Tung Tung Sahur (OpenGL / GLUT)

A 3D **Tung Tung Sahur** character model built with C++ and OpenGL (FreeGLUT/GLUT). It features wood texture mapping (`wood.bmp`), simple 3D facial features, fingers and toes, and manual controls for the arms and wrists.

> Note: Inline source comments and `assert` error messages inside the C++ files are written in Indonesian.

## File Structure
- `tung tung sahur.cpp` — Main rendering code, lighting, arm-swing animation, and keyboard controls.
- `image.cpp` — BMP image loader implementation (`loadBMP`).
- `imageloader.h` — Declarations for the `Image` class and `loadBMP`.
- `wood.bmp` — Uncompressed 24-bit or 32-bit BMP wood texture for the body, arms, and legs.

## Features
- Textured body, arms, and legs using `wood.bmp` with `GL_LIGHT0` lighting.
- 3D facial details (eyes, pupils, nose, eyebrows, mouth), five fingers per hand, and five toes per foot.
- Automatic arm-swing toggle using `SPACE`.
- Manual rotation controls for the camera, arms, and wrists.

## Requirements
- A C++ compiler (`g++` / MinGW) or an IDE such as Dev-C++.
- OpenGL, GLU, and GLUT / FreeGLUT.
- `imageloader.h`, `image.cpp`, and `wood.bmp` (uncompressed 24-bit or 32-bit BMP) placed in the same directory when running the program.

## Build & Run

Wrap `"tung tung sahur.cpp"` in quotes when compiling from a terminal because the filename contains spaces.

**Windows (MinGW + FreeGLUT):**
```bash
g++ "tung tung sahur.cpp" image.cpp -o tung_tung_sahur -lfreeglut -lglu32 -lopengl32
./tung_tung_sahur
```

**Linux (FreeGLUT):**
```bash
g++ "tung tung sahur.cpp" image.cpp -o tung_tung_sahur -lglut -lGLU -lGL -lm
./tung_tung_sahur
```

## Keyboard Controls

| Key | Action |
| :--- | :--- |
| `W` / `S` or Up / Down Arrow | Rotate character around the X-axis |
| `A` / `D` or Left / Right Arrow | Rotate character around the Z-axis |
| `SPACE` | Toggle arm-swing animation |
| `Q` / `E` | Move left arm backward / forward |
| `Z` / `C` | Move right arm backward / forward |
| `U` / `J` | Rotate left wrist |
| `O` / `L` | Rotate right wrist |
| `I` / `K` | Bend left wrist up / down |
| `P` / `B` | Bend right wrist up / down |
| `y` / `h` | Tilt left wrist sideways |
| `v` / `m` | Tilt right wrist sideways |
| `ESC` | Exit the program |

## Credits
- The BMP image loader (`imageloader.h` and `image.cpp`) is adapted from the [Video Tutorials Rock](http://videotutorialsrock.com) OpenGL tutorial, with the original permission notice kept inside `imageloader.h`.
