add_subdirectory(texture)
add_subdirectory(factory)

target_sources(${PROJECT_NAME}
    PRIVATE
        entrypoint.cpp
)
