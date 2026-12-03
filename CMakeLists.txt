cmake_minimum_required(VERSION 3.21)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (PROJECT_SOURCE_DIR STREQUAL PROJECT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not allowed. Use a separate build directory.")
endif()

project(Ton618Bg VERSION 1.0.0 LANGUAGES CXX)

file(GLOB_RECURSE MOD_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

if (NOT MOD_SOURCES)
    message(FATAL_ERROR "No C++ source files found in src/")
endif()

add_library(${PROJECT_NAME} SHARED ${MOD_SOURCES})

if (DEFINED ENV{GEODE_SDK})
    set(GEODE_SDK_PATH "$ENV{GEODE_SDK}")
elseif (DEFINED GEODE_SDK)
    set(GEODE_SDK_PATH "${GEODE_SDK}")
else()
    message(FATAL_ERROR "GEODE_SDK is not set. Set the GEODE_SDK environment variable or pass -DGEODE_SDK=...")
endif()

add_subdirectory("${GEODE_SDK_PATH}" "${CMAKE_CURRENT_BINARY_DIR}/geode")

setup_geode_mod(${PROJECT_NAME} EXTERNALS)

if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive-)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

if (ANDROID AND CMAKE_ANDROID_ARCH_ABI STREQUAL "arm64-v8a")
    target_compile_definitions(${PROJECT_NAME} PRIVATE TON618_ANDROID64=1)
endif()
