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
    message(FATAL_ERROR "The current Kjarn platform layer supports Windows only.")
endif()

if(MSVC)
    set(KJARN_COMPILE_OPTIONS /W4 /permissive-)
else()
    set(KJARN_COMPILE_OPTIONS -Wall -Wextra -Wpedantic)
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
 "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
add_library(Kjarn::Core ALIAS KjarnCore)

target_include_directories(KjarnCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
        ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(KjarnCore PRIVATE ${KJARN_COMPILE_OPTIONS})

# --------------------------------------------------
# Win32 Platform
# --------------------------------------------------

add_library(KjarnPlatformWin32 STATIC
    Platform/Win32/Window.cpp
    Platform/Win32/Input.cpp
 "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
add_library(Kjarn::PlatformWin32 ALIAS KjarnPlatformWin32)

target_include_directories(KjarnPlatformWin32
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
)

target_compile_definitions(KjarnPlatformWin32 PUBLIC UNICODE _UNICODE NOMINMAX)

target_link_libraries(KjarnPlatformWin32
    PUBLIC
        Kjarn::Core
        user32
)

target_compile_options(KjarnPlatformWin32 PRIVATE ${KJARN_COMPILE_OPTIONS})

# --------------------------------------------------
# GDI Renderer
# --------------------------------------------------

add_library(KjarnRendererGDI STATIC
    Renderer/Win32/GdiRenderer.cpp
 "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
add_library(Kjarn::RendererGDI ALIAS KjarnRendererGDI)

target_include_directories(KjarnRendererGDI
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Core/include
)

target_compile_definitions(KjarnRendererGDI PUBLIC UNICODE _UNICODE NOMINMAX)

target_link_libraries(KjarnRendererGDI
    PUBLIC
        Kjarn::Core
        gdi32
        user32
)

target_compile_options(KjarnRendererGDI PRIVATE ${KJARN_COMPILE_OPTIONS})

# --------------------------------------------------
# GAPI (Software Rasterizer)
# --------------------------------------------------

add_library(GAPI STATIC
    GAPI/src/Rasterizer.cpp
    GAPI/src/Renderer.cpp
 "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
target_include_directories(GAPI PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/GAPI/include)

if(WIN32)
    target_link_libraries(GAPI PUBLIC gdi32)
endif()

# --------------------------------------------------
# Sandbox UI
# --------------------------------------------------

add_library(KjarnSandboxUI STATIC
    Sandbox/UI/Rendering/UIDrawList.cpp
    Sandbox/UI/Rendering/Win32/GdiUIDrawBackend.cpp
 "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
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

target_compile_options(KjarnSandboxUI PRIVATE ${KJARN_COMPILE_OPTIONS})

# --------------------------------------------------
# Tests
# --------------------------------------------------

add_executable(GapiMathTest Tests/test_math.cpp "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
target_link_libraries(GapiMathTest PRIVATE GAPI)

add_executable(GapiRasterizerTest Tests/RasterizerTest.cpp "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")
target_link_libraries(GapiRasterizerTest PRIVATE GAPI)

# --------------------------------------------------
# Sandbox Application
# --------------------------------------------------

add_executable(KjarnSandbox Sandbox/main.cpp "Sandbox/Editor/Core/EditorViewport.h" "Renderer/Win32/ScopedGdiState.h")

target_include_directories(KjarnSandbox PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/GAPI/include)

target_link_libraries(KjarnSandbox
    PRIVATE
        Kjarn::Core
        Kjarn::PlatformWin32
        Kjarn::RendererGDI
        Kjarn::SandboxUI
        GAPI
)

target_compile_options(KjarnSandbox PRIVATE ${KJARN_COMPILE_OPTIONS})