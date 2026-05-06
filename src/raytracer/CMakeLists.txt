cmake_minimum_required(VERSION 3.28.3)

project(${PROJECT_NAME})

add_subdirectory(entity/)

target_sources(${PROJECT_NAME}
    PRIVATE
        Ray.cpp
        APluginLibrary.cpp
        CoreEngine.cpp
        Camera.cpp
)
