
cmake_minimum_required(VERSION 3.20)

project(Kjarn
    VERSION 0.1.0
    DESCRIPTION "Kjarn Game Engine"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR
        "The current Kjarn platform layer supports Windows only."
    )
endif()

if(MSVC)
    set(KJARN_COMPILE_OPTIONS
        /W4
        /permissive-
    )
else()
    set(KJARN_COMPILE_OPTIONS
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

# --------------------------------------------------
# Core
# --------------------------------------------------

add_library(KjarnCore STATIC
    Core/src/Application.cpp
    Core/src/Time.cpp
    Core/src/Camera.cpp
    Core/src/Scene/Scene.cpp
    Core/src/Scene/SceneSerializer.cpp

    Core/include/Core/Application.h
    Core/include/Core/Camera.h
    Core/include/Core/Color.h
    Core/include/Core/IRenderer.h
    Core/include/Core/IWindow.h
    Core/include/Core/Physics.h
    Core/include/Core/Time.h

    Core/include/Core/Scene/Entity.h
    Core/include/Core/Scene/EntityId.h
    Core/include/Core/Scene/Scene.h
    Core/include/Core/Scene/SceneSerializer.h
    Core/include/Core/Scene/Transform.h
    Core/include/Core/Tilemap.h
 "Sandbox/Editor/Core/EditorApplication.h" "Sandbox/Editor/Core/EditorApplication.cpp")

add_library(Kjarn::Core ALIAS KjarnCore)

target_include_directories(KjarnCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(KjarnCore
    PRIVATE ${KJARN_COMPILE_OPTIONS}
)

# --------------------------------------------------
# Win32 Platform
# --------------------------------------------------

add_library(KjarnPlatformWin32 STATIC
    Platform/Win32/Window.cpp
    Platform/Win32/Input.cpp
 "Sandbox/Editor/Core/EditorApplication.h" "Sandbox/Editor/Core/EditorApplication.cpp")

add_library(Kjarn::PlatformWin32 ALIAS KjarnPlatformWin32)

target_include_directories(KjarnPlatformWin32
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
)

target_compile_definitions(KjarnPlatformWin32
    PUBLIC UNICODE _UNICODE NOMINMAX
)

target_link_libraries(KjarnPlatformWin32
    PUBLIC
        Kjarn::Core
        user32
)

target_compile_options(KjarnPlatformWin32
    PRIVATE ${KJARN_COMPILE_OPTIONS}
)

# --------------------------------------------------
# GDI Renderer
# --------------------------------------------------

add_library(KjarnRendererGDI STATIC
    Renderer/Win32/GdiRenderer.cpp
 "Sandbox/Editor/Core/EditorApplication.h" "Sandbox/Editor/Core/EditorApplication.cpp")

add_library(Kjarn::RendererGDI ALIAS KjarnRendererGDI)

target_include_directories(KjarnRendererGDI
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
)

target_compile_definitions(KjarnRendererGDI
    PUBLIC UNICODE _UNICODE NOMINMAX
)

target_link_libraries(KjarnRendererGDI
    PUBLIC
        Kjarn::Core
        gdi32
        user32
)

target_compile_options(KjarnRendererGDI
    PRIVATE ${KJARN_COMPILE_OPTIONS}
)

# --------------------------------------------------
# Sandbox UI
# --------------------------------------------------

add_library(KjarnSandboxUI STATIC
    Sandbox/UI/Rendering/UIDrawList.cpp
    Sandbox/UI/Rendering/Win32/GdiUIDrawBackend.cpp

    Sandbox/UI/Rendering/IUIDrawBackend.h
    Sandbox/UI/Rendering/UIDrawCommand.h
    Sandbox/UI/Rendering/UIDrawList.h
    Sandbox/UI/Rendering/UIGeometry.h
    Sandbox/UI/Rendering/Win32/GdiUIDrawBackend.h
 "Sandbox/Editor/Core/EditorApplication.h" "Sandbox/Editor/Core/EditorApplication.cpp")

add_library(Kjarn::SandboxUI ALIAS KjarnSandboxUI)

target_include_directories(KjarnSandboxUI
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
)

target_link_libraries(KjarnSandboxUI
    PUBLIC
        Kjarn::RendererGDI
        gdi32
        user32
)

target_compile_options(KjarnSandboxUI
    PRIVATE ${KJARN_COMPILE_OPTIONS}
)

# --------------------------------------------------
# Sandbox Application
# --------------------------------------------------

add_executable(KjarnSandbox
    Sandbox/main.cpp
 "Sandbox/Editor/Core/EditorApplication.h" "Sandbox/Editor/Core/EditorApplication.cpp")

target_link_libraries(KjarnSandbox
    PRIVATE
        Kjarn::Core
        Kjarn::PlatformWin32
        Kjarn::RendererGDI
        Kjarn::SandboxUI
)

target_compile_options(KjarnSandbox
    PRIVATE ${KJARN_COMPILE_OPTIONS}
)
