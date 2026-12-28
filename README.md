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

## Windows setup

This is a source snapshot. Third-party dependencies and build outputs are excluded. Use Visual Studio 2022 with the v143 C++ toolset, an x64 configuration and a graphics driver supporting OpenGL 4.6. The clean checkout has not been build-tested.

Place the following dependencies under GLREFACTOR before opening GLREFACTOR.sln.

| Dependency | Expected files |
| --- | --- |
| [GLAD](https://github.com/Dav1dde/glad) 0.1.36, OpenGL 4.6 core, C loader | include/glad/glad.c, include/glad/glad.h, include/KHR/khrplatform.h |
| [GLFW](https://www.glfw.org/) | include/GLFW/glfw3.h and lib/glfw3.lib (x64) |
| [GLM](https://github.com/g-truc/glm) | include/GLM/glm.hpp and its sibling headers and subdirectories |
| [stb_image](https://github.com/nothings/stb) | include/STBI/stb_image.h |

Run with GLREFACTOR as the working directory so relative paths to res/Objs and res/Shaders resolve. The .obj files in res/Objs are Wavefront meshes, not compiler output.
