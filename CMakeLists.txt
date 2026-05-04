cmake_minimum_required(VERSION 3.28.3)

set(PROJECT_NAME raytracer)

project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 20)

include_directories(include)

add_executable(${PROJECT_NAME})

add_subdirectory(src)

find_library(LIBCONFIGPP_LIBRARY config++ REQUIRED)

target_link_libraries(${PROJECT_NAME}
        PRIVATE
        ${LIBCONFIGPP_LIBRARY}
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:${PROJECT_NAME}>
        ${PROJECT_SOURCE_DIR}/$<TARGET_FILE_NAME:${PROJECT_NAME}>
)
