# GraphicsEngine

A C++ and OpenGL engine I built to explore real-time rendering and rigid-body physics. The test scene uses 300 point lights. A debug view draws bounding boxes so I can inspect collisions as objects rotate.

[Portfolio](https://natjabb.squarespace.com/) · [Physics demo (GIF)](https://images.squarespace-cdn.com/content/v1/66195af23eea261c20e412cc/0b95fb04-67b4-4051-bde4-40cc0289f549/PhysicsExample.gif?format=750w)

![Colored point lights illuminating two fish in an engine test scene](https://images.squarespace-cdn.com/content/v1/66195af23eea261c20e412cc/3aa9c01b-b136-4633-b604-e449274f3e1f/engineFish.png?format=750w)

## Reading the code

- [Engine loop](GLREFACTOR/Engine.cpp) updates the player and physics before drawing each frame.
- [Renderer](GLREFACTOR/Renderer/Renderer.cpp) separates geometry and lighting, then runs bloom, blending, forward rendering and debug drawing.
- [Lighting shader](GLREFACTOR/res/Shaders/LightingPass.frag) reads positions and normals from the G-buffer and accumulates point light contributions per pixel.
- [Physics](GLREFACTOR/Core/Physics.cpp) filters collision pairs with axis-aligned bounds before testing oriented boxes. An experimental boat model samples water height at eight points and applies buoyancy and drag locally.
- [Water](GLREFACTOR/Core/Water.cpp) and the [wave vertex shader](GLREFACTOR/res/Shaders/OceanWave.vert) use the same sinusoidal surface for simulation and rendering.

## Build and run on Windows

Use **Visual Studio 2022** with **Desktop development with C++**, the MSVC v143 toolset and a Windows SDK. The renderer requires an OpenGL 4.6 graphics driver.

1. Clone the repository or download and extract the ZIP.
2. Open [GLREFACTOR.sln](GLREFACTOR.sln) and select **Release | x64** or **Debug | x64**.
3. Press **F5** to build and run. The first build unpacks the bundled dependencies automatically.

To run outside Visual Studio, launch `GraphicsEngine.exe` from the build output folder (for example, `x64/Release`). Keep the generated `res` folder beside it. The `.obj` files in `res/Objs` are Wavefront meshes.

## Controls

The scene starts paused and captures the mouse. Press **Y** to toggle physics or **Right Arrow** to advance one step while paused. Press **T** to switch cameras. In free camera mode, use **WASD** to move, the **mouse** to look around, and **Space** and **Left Ctrl** to move up and down. Press **Esc** to exit.

## Third-party dependencies

[The dependency archive](vendor/graphics-deps.zip) contains [GLAD](https://github.com/Dav1dde/glad/tree/v0.1.36) 0.1.36 (OpenGL 4.6 core), [GLFW](https://github.com/glfw/glfw/releases/tag/3.4) 3.4 (Windows source), [GLM](https://github.com/g-truc/glm/tree/0.9.9.8) 0.9.9.8 and [stb_image](https://github.com/nothings/stb/blob/21866938dc8288aec83f31bb02e655a0d3847cd7/stb_image.h) 2.34. MSBuild extracts the files and their licenses to `GLREFACTOR/out/vendor/`. GLFW and GLAD compile with the engine. No additional downloads are needed.
## Build and run on Windows

Use **Visual Studio 2022** with **Desktop development with C++**, the MSVC v143 toolset and a Windows SDK. The renderer requires an OpenGL 4.6 graphics driver.

1. Clone the repository or download and extract the ZIP.
2. Open [GLREFACTOR.sln](GLREFACTOR.sln) and select **Release | x64** or **Debug | x64**.
3. Press **F5** to build and run. The first build unpacks the bundled dependencies automatically.

To run outside Visual Studio, launch `GraphicsEngine.exe` from the build output folder (for example, `x64/Release`). Keep the generated `res` folder beside it. The `.obj` files in `res/Objs` are Wavefront meshes.

## Controls

The scene starts paused and captures the mouse. Press **Y** to toggle physics or **Right Arrow** to advance one step while paused. Press **T** to switch cameras. In free camera mode, use **WASD** to move, the **mouse** to look around, and **Space** and **Left Ctrl** to move up and down. Press **Esc** to exit.

## Third-party dependencies

[The dependency archive](vendor/graphics-deps.zip) contains [GLAD](https://github.com/Dav1dde/glad/tree/v0.1.36) 0.1.36 (OpenGL 4.6 core), [GLFW](https://github.com/glfw/glfw/releases/tag/3.4) 3.4 (Windows source), [GLM](https://github.com/g-truc/glm/tree/0.9.9.8) 0.9.9.8 and [stb_image](https://github.com/nothings/stb/blob/21866938dc8288aec83f31bb02e655a0d3847cd7/stb_image.h) 2.34. MSBuild extracts the files and their licenses to `GLREFACTOR/out/vendor/`. GLFW and GLAD compile with the engine. No additional downloads are needed.
