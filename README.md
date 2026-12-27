# 3d Render Engine

A simple 3D render engine written in C++17 with OpenGL 3.3 core. It loads and renders OBJ models.

The math behind the engine is documented in [math](math/README.md).

## Dependencies

- A C++17 compiler
- CMake 3.10 or newer
- OpenGL 3.3 or newer
- [GLFW](https://www.glfw.org/) (window and input)
- [GLEW](https://glew.sourceforge.net/) (OpenGL function loading)
- [GLM](https://github.com/g-truc/glm) (vector and matrix math)

Without an argument the program starts `simulations/sls.txt`. To start another simulation, pass its file: `3d_render_engine path/to/file.txt`.

All values are in meters, seconds and degrees.

Shaders and models are loaded from the source folder, so configure the build again if you move the project. Drag to orbit, Shift + drag or right drag to pan and scroll to zoom.


## Project structure


`src/engine/` engine, camera, meshes, shaders and OBJ loader \
`simulations/` settings of each simulation: model, air and particles \
`shaders/` GLSL vertex and fragment shaders \
`assets/` models and images \
`math/` documentation of the math 


> [!NOTE]
> [Claude](https://claude.com) was used to aid with parts of this project.

## License

Licensed under the [Apache License 2.0](LICENSE). You can use, modify and share the code, also commercially. If you redistribute it, keep the license and the [NOTICE](NOTICE) file and mark the files you changed.
