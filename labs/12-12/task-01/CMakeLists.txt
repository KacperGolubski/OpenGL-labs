cmake_minimum_required(VERSION 3.20)

project(OpenGL_Learning LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(OpenGL REQUIRED)

add_executable(OpenGL_Learning
        main.cpp
        CProgram.cpp    
        CMesh.cpp
        CTexture.cpp
        CTexture.h
        glad.c
)

target_include_directories(OpenGL_Learning PRIVATE
        Libraries/include
)

target_link_libraries(OpenGL_Learning PRIVATE
        glfw
        glm::glm
        OpenGL::GL
)

add_custom_target(copy_scene_assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_CURRENT_SOURCE_DIR}/assets"
                "$<TARGET_FILE_DIR:OpenGL_Learning>/assets"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_CURRENT_SOURCE_DIR}/vertex.glsl"
                "${CMAKE_CURRENT_SOURCE_DIR}/fragment.glsl"
                "$<TARGET_FILE_DIR:OpenGL_Learning>"
        VERBATIM
)
add_dependencies(OpenGL_Learning copy_scene_assets)
