cmake_minimum_required(VERSION 3.10.0)
project(3d_render_engine VERSION 1.0.0)
set(dependencies OpenGL::GL glfw GLEW::GLEW)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(GLEW REQUIRED)

add_executable(
    3d_render_engine
    src/main.cpp 
    src/engine/engine.cpp 
    src/engine/shader.cpp 
    src/engine/mesh.cpp 
    src/objects/object.cpp
    src/objects/triangle.cpp
    src/objects/cube.cpp
    src/objects/polygon.cpp
    src/objects/tree.cpp
    src/cli/cli.cpp
    )
target_include_directories(3d_render_engine PRIVATE src)
target_link_libraries(3d_render_engine PRIVATE ${dependencies})

add_custom_target(run COMMAND 3d_render_engine DEPENDS 3d_render_engine)