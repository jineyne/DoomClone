cmake_minimum_required(VERSION 3.14)

project(DoomCloneGame
    LANGUAGES CXX)

add_executable(DoomCloneGame
    main.cpp
)

target_link_libraries(DoomCloneGame
    PRIVATE
        DoomCloneEngine
)

target_include_directories(DoomCloneGame
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../engine
)

