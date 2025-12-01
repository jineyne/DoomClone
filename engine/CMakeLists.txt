cmake_minimum_required(VERSION 3.14)

project(DoomCloneEngine
    LANGUAGES CXX)

find_package(glfw3 3.3 REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

add_library(DoomCloneEngine STATIC
    core/Application.cpp
    core/Log.cpp
    core/Time.cpp
    core/ImGuiLayer.cpp
    core/GUIUtility.cpp
    window/Window.cpp
    window/Input.cpp
    graphics/GLContext.cpp
    graphics/Camera.cpp
    graphics/ShaderProgram.cpp
    graphics/Material.cpp
    graphics/Mesh.cpp
    graphics/Texture.cpp
    graphics/Renderer.cpp
    level/LevelGeometry.cpp
    level/LevelMap.cpp
    physics/LevelCollision.cpp
    physics/CharacterMovement.cpp
    physics/Raycast.cpp
    physics/PhysicsWorld.h
    physics/SimplePhysicsWorld.cpp
    resource/ResourceManager.cpp
    scene/Actor.cpp
    scene/Scene.cpp
    scene/SceneManager.cpp
    "graphics/stb_image.h")

target_include_directories(DoomCloneEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(DoomCloneEngine
    PUBLIC
        glfw
        glad::glad
        imgui::imgui
)
