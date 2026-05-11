add_subdirectory(entity)
add_subdirectory(factory)

target_sources(${PROJECT_NAME}
    PRIVATE
        entrypoint.cpp
        PrimitivesPlugin.cpp
)
