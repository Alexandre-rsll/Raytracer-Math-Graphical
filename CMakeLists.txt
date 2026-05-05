cmake_minimum_required(VERSION 3.28.3)

set(PROJECT_NAME raytracer)

project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

if (NOT MSVC)
    add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.)
endif()

add_executable(${PROJECT_NAME})

add_subdirectory(src)
add_subdirectory(plugins)

find_package(libconfig CONFIG REQUIRED)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    libconfig::libconfig
)

option(DBG "Debug mode" OFF)

if (DBG)
    message("DEBUG MODE")
    add_compile_definitions(DBG)
endif ()

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:${PROJECT_NAME}>
        ${PROJECT_SOURCE_DIR}/$<TARGET_FILE_NAME:${PROJECT_NAME}>
)
