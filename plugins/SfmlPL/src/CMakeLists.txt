cmake_minimum_required(VERSION 3.28.3)

project(${PROJECT_NAME})

target_sources(${PROJECT_NAME}
    PRIVATE
        entrypoint.cpp
        GUI.cpp
)
