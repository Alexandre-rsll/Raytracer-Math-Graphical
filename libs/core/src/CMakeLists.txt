add_subdirectory(dlib)

target_sources(${PROJECT_NAME}
    PRIVATE
        Ray.cpp
        CoreEngine.cpp
        Camera.cpp
)
