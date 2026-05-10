cmake_minimum_required(VERSION 3.20)

project(raytracer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME} src/main.cpp)

add_subdirectory(libs)
add_subdirectory(plugins)

target_link_libraries(${PROJECT_NAME} PRIVATE core)
