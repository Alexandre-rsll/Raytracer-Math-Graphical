cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(core)

add_library(${PROJECT_NAME} STATIC)
add_subdirectory(src)

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_options(${PROJECT_NAME} PRIVATE -fPIC)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBCONFIG REQUIRED libconfig++)

target_include_directories(${PROJECT_NAME} PUBLIC ${LIBCONFIG_INCLUDE_DIRS})
target_link_directories(${PROJECT_NAME} PUBLIC ${LIBCONFIG_LIBRARY_DIRS})
target_link_libraries(${PROJECT_NAME} PUBLIC ${LIBCONFIG_LIBRARIES})

target_link_libraries(${PROJECT_NAME} PUBLIC cli)
target_link_libraries(${PROJECT_NAME} PUBLIC math)

target_link_libraries(${PROJECT_NAME} PUBLIC logger)
