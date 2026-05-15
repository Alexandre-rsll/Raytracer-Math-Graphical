add_subdirectory(dlib)
add_subdirectory(renderer)

target_sources(${PROJECT_NAME}
    PRIVATE
        Ray.cpp
        CoreEngine.cpp
        Camera.cpp
        SceneParser.cpp
        Scene.cpp
        BVH.cpp
)
