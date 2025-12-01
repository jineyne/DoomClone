cmake_minimum_required(VERSION 3.14)

project(DoomCloneGame
    LANGUAGES CXX)

add_executable(DoomCloneGame
    main.cpp
    GameSceneBuilder.cpp
    GameScene.cpp
    actors/Player.cpp
    actors/Enemy.cpp
    actors/WallActor.cpp
    actors/FloorActor.cpp
    actors/CeilingActor.cpp
    actors/CubeActor.cpp
    actors/DoorActor.cpp
    actors/KeyActor.cpp
    actors/StaticMapActor.cpp
)

target_link_libraries(DoomCloneGame
    PRIVATE
        DoomCloneEngine
)

target_include_directories(DoomCloneGame
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/../engine
)
