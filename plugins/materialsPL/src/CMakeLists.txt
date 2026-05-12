add_subdirectory(material)
add_subdirectory(factory)

target_sources(${PROJECT_NAME}
    PRIVATE
        entrypoint.cpp
        MaterialsPlugin.cpp
)
