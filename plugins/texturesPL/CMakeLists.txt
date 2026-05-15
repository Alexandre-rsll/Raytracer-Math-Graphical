cmake_minimum_required(VERSION 3.20)

project(TexturesPL)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(${PROJECT_NAME} SHARED)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(src)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBSFML REQUIRED sfml-graphics)

target_include_directories(${PROJECT_NAME} PRIVATE ${LIBSFML_INCLUDE_DIRS})
target_link_directories(${PROJECT_NAME} PRIVATE ${LIBSFML_LIBRARY_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBSFML_LIBRARIES})
target_link_libraries(${PROJECT_NAME} PRIVATE core)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:${PROJECT_NAME}>
        ${PROJECT_SOURCE_DIR}/../$<TARGET_FILE_NAME:${PROJECT_NAME}>
)

set(COPIED_LIB "${PROJECT_SOURCE_DIR}/../${PROJECT_NAME}${CMAKE_SHARED_LIBRARY_SUFFIX}")

add_custom_target(extra_clean_${PROJECT_NAME}
        COMMAND ${CMAKE_COMMAND} -E remove -f ${COPIED_LIB}
)

set_property(DIRECTORY APPEND PROPERTY ADDITIONAL_MAKE_CLEAN_FILES ${COPIED_LIB})
