cmake_minimum_required(VERSION 3.10)
project(My3DViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

add_executable(My3DViewer
    src/main.cpp
    src/ViewerWindow.cpp
    src/OpenglRenderSystem.cpp
    src/GeometryPrimitives.cpp
    external/glad/src/glad.c
)

target_include_directories(My3DViewer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include
)

target_link_libraries(My3DViewer PRIVATE
    glfw
    glm::glm
)
