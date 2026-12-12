# OpenGL Labs

Small graphics programs built while learning C++, OpenGL and GLSL.

## Projects

| Project | Description | Controls |
| --- | --- | --- |
| [25.10 — Task 01](labs/25-10/task-01/) | Scene switching and a movable house | Space: switch scenes · W/A/S/D: move the house · Esc: exit |
| [07.11 — Task 01](labs/07-11/task-01/) | Indexed rendering of the object from `co-to-jest.h` with random vertex colors | Esc: exit |
| [07.11 — Task 02](labs/07-11/task-02/) | Scene switching and matrix-based house rotation around the X, Y and Z axes | Space: switch scenes · W/S: rotate around X · D/A: rotate around Y · Q/E: rotate around Z · Esc: exit |
| [07.11 — Task 03](labs/07-11/task-03/) | Indexed rendering of object A and two copies of object B with independent transformations | A/D: rotate object A around Z · W/S: scale one copy of object B · Esc: exit |
| [07.11 — Task 04](labs/07-11/task-04/) | Four viewports displaying the same object with different shader transformations | Esc: exit |
| [21.11 — Task 01](labs/21-11/task-01/) | 3D scene with OBJ models, colored meshes, repeated grass and two rotating rocks | W/S: rotate around X · A/D: rotate around Y · left mouse drag: rotate · =/− or scroll: move scene closer/farther · Esc: exit |
| [21.11 — Task 02](labs/21-11/task-02/) | Animated OBJ scene with a spinning monkey and four cones orbiting it | W/S: rotate around X · A/D: rotate around Y · left mouse drag: rotate · =/− or scroll: move scene closer/farther · Esc: exit |
| [28.11 — Task 01](labs/28-11/task-01/) | A square formed by two triangles with UV coordinates mapping a texture across the whole surface. Two additional textures are combined with the base texture in the fragment shader using `mix` and their alpha channels. | left mouse drag: rotate · scroll: move scene closer/farther · Esc: exit |
| [28.11 — Task 02](labs/28-11/task-02/) | A cube loaded from an OBJ file and covered with a paper texture. The fragment shader uses `discard` to cut holes at the red spots based on their RGB values. | W/S: rotate around X · A/D: rotate around Y · left mouse drag: rotate · =/− or scroll: move scene closer/farther · Esc: exit |
| [12.12 — Task 01](labs/12-12/task-01/) | Textured terrain, grass, a rock and four spheres spinning around their own axes and orbiting a shared center. Point lighting uses per-fragment Phong shading and the lecture formulas for Phong and Blinn–Phong specular reflection. Each object has material parameters, including matte and shiny spheres. The scene uses the CMesh, CTexture and CProgram classes. | 1: Phong · 2: Blinn–Phong · L: toggle lighting · W/S: rotate around X · A/D: rotate around Y · left mouse drag: rotate scene · =/− or scroll: move camera closer/farther · Esc: exit |

## Requirements

- C++20 compiler
- CMake 3.20+
- GLFW 3
- GLM (used in the 21.11, 28.11 and 12.12 tasks)
- OpenGL 3.3 Core Profile

GLAD is included in each project.

## Build and run

Each project has its own `CMakeLists.txt`. For example, from the repository root:

```bash
cd labs/07-11/task-01
cmake -S . -B build
cmake --build build
./build/OpenGL_Learning
```

For the 21.11 and 28.11 tasks, CMake copies the required GLSL files and scene assets (OBJ models or textures) next to the executable. Run each executable by its path from any working directory. For earlier tasks, use the task directory as the working directory so the executable can find the GLSL files.

For the 12.12 task, CMake copies the entire `assets/` directory next to the executable and places the GLSL files alongside it. Run `./build/OpenGL_Learning` from the task directory. New models and textures placed in `assets/` are copied on the next build.
