add_subdirectory(light)
add_subdirectory(factory)

target_sources(${PROJECT_NAME}
    PRIVATE
        entrypoint.cpp
        LightsPlugin.cpp
)
