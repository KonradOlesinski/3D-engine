cmake_minimum_required(VERSION 3.20)

project(Silnik3D VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_path(GLFW_INCLUDE_DIR
    NAMES GLFW/glfw3.h
    PATHS
        C:/MinGW/include
)

find_library(GLFW_LIBRARY
    NAMES glfw3 libglfw3.a
    PATHS
        C:/MinGW/lib
)

find_path(GLM_INCLUDE_DIR
    NAMES glm/glm.hpp
    PATHS
        C:/MinGW/include
)

find_library(OPENGL_LIBRARY
    NAMES opengl32 libopengl32.a
    PATHS
        C:/MinGW/x86_64-w64-mingw32/lib
)

if(NOT GLFW_INCLUDE_DIR OR NOT GLFW_LIBRARY)
    message(FATAL_ERROR "Nie znaleziono GLFW. Ustaw GLFW_INCLUDE_DIR oraz GLFW_LIBRARY.")
endif()

if(NOT GLM_INCLUDE_DIR)
    message(FATAL_ERROR "Nie znaleziono GLM. Ustaw GLM_INCLUDE_DIR.")
endif()

if(NOT OPENGL_LIBRARY)
    message(FATAL_ERROR "Nie znaleziono biblioteki OpenGL. Ustaw OPENGL_LIBRARY.")
endif()

add_executable(Silnik3D
    src/BitmapHandler.cpp
    src/Engine.cpp
    src/GameObject.cpp
    src/Lighting.cpp
    src/Observer.cpp
    src/PrimitiveRenderer.cpp
    src/Texture2D.cpp
    src/main.cpp
)

target_include_directories(Silnik3D
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/vendor/stb
        ${GLFW_INCLUDE_DIR}
        ${GLM_INCLUDE_DIR}
)

target_link_libraries(Silnik3D
    PRIVATE
        ${GLFW_LIBRARY}
        ${OPENGL_LIBRARY}
        gdi32
        user32
        shell32
)

if(MINGW)
    target_link_libraries(Silnik3D PRIVATE winmm)
endif()

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
    file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")
endif()
