cmake_minimum_required(VERSION 3.14)

project(DoomCloneEngine
    LANGUAGES CXX)

find_package(glfw3 3.3 REQUIRED)
find_package(glad CONFIG REQUIRED)

add_library(DoomCloneEngine STATIC
    core/Application.cpp
    core/Log.cpp
    core/Time.cpp
    window/Window.cpp
    window/Input.cpp
    graphics/GLContext.cpp
    graphics/Camera.cpp
    graphics/ShaderProgram.cpp
    graphics/Mesh.cpp
    graphics/Texture.cpp
    graphics/Renderer.cpp
    level/LevelMap.cpp
    level/LevelCollision.cpp
    resource/ResourceManager.cpp
    scene/Actor.cpp
    scene/Scene.cpp
    scene/SceneManager.cpp
    scene/CubeActor.cpp
    scene/WallActor.cpp
    scene/FloorActor.cpp
    scene/CeilingActor.cpp
    scene/Enemy.cpp
    scene/WallActor.cpp
    scene/Player.cpp
    "graphics/stb_image.h")

target_include_directories(DoomCloneEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(DoomCloneEngine
    PUBLIC
        glfw
        glad::glad
)
