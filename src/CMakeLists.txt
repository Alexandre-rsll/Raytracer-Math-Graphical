cmake_minimum_required(VERSION 3.28.3)

project(${PROJECT_NAME})

add_subdirectory(raytracer/)
add_subdirectory(math/)
add_subdirectory(cli/)
add_subdirectory(logger/)
add_subdirectory(multithreading/)

target_sources(${PROJECT_NAME}
    PRIVATE
        main.cpp
)
