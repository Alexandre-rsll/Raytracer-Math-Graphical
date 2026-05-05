cmake_minimum_required(VERSION 3.28.3)

set(PROJECT_NAME raytracer)

project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.)

add_executable(${PROJECT_NAME})

add_subdirectory(src)
add_subdirectory(plugins)

find_library(LIBCONFIGPP_LIBRARY config++ REQUIRED)

option(DBG "Debug mode" OFF)

if (DBG)
    message("DEBUG MODE")
    add_compile_definitions(DBG)
endif ()


target_link_libraries(${PROJECT_NAME}
        PRIVATE
        ${LIBCONFIGPP_LIBRARY}
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:${PROJECT_NAME}>
        ${PROJECT_SOURCE_DIR}/$<TARGET_FILE_NAME:${PROJECT_NAME}>
)
