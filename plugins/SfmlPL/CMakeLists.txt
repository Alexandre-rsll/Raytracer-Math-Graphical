cmake_minimum_required(VERSION 3.28.3)

set(PROJECT_NAME SfmlPL)

project(${PROJECT_NAME})

set(CMAKE_CXX_STANDARD 20)

include_directories(
        include
        ../../include
)

if (NOT MSVC)
    add_compile_options(-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.)
endif()

add_library(${PROJECT_NAME} SHARED)

set_target_properties(${PROJECT_NAME} PROPERTIES
        PREFIX ""
)

add_subdirectory(src)

option(DBG "Debug mode" OFF)

if (DBG)
    message("DEBUG MODE")
    add_compile_definitions(DBG)
endif ()

find_package(libconfig CONFIG QUIET)

if (TARGET libconfig::libconfig)
    target_link_libraries(${PROJECT_NAME} PRIVATE libconfig::libconfig)

else()
    find_package(PkgConfig QUIET)

    if (PkgConfig_FOUND)
        pkg_check_modules(LIBCONFIG REQUIRED libconfig++)

        target_include_directories(${PROJECT_NAME} PRIVATE ${LIBCONFIG_INCLUDE_DIRS})
        target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBCONFIG_LIBRARIES})

    else()
        find_library(LIBCONFIG_LIBRARY config++ REQUIRED)

        target_link_libraries(${PROJECT_NAME} PRIVATE ${LIBCONFIG_LIBRARY})
    endif()

endif()

target_link_libraries(${PROJECT_NAME} PRIVATE sfml-graphics)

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
