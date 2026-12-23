cmake_minimum_required(VERSION 3.20)

project(ppltk VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(PPLTK_BUILD_DEMO "Build the ppltk demo application" ${PROJECT_IS_TOP_LEVEL})
option(PPLTK_ENABLE_SDL3 "Enable SDL3 backend" ON)
option(PPLTK_ENABLE_SDL2 "Enable SDL2 backend" OFF)
option(PPLTK_SDL3_GPU_RENDERER "Enable SDL3 GPU renderer support" OFF)

set(_pplib8_search_hints
    "$ENV{PPLIB8_ROOT}"
    "$ENV{HOME}"
    "$ENV{USERPROFILE}"
)
if(WIN32 AND DEFINED ENV{USERNAME})
    list(APPEND _pplib8_search_hints "C:/msys64/home/$ENV{USERNAME}")
endif()

find_package(pplib8 CONFIG REQUIRED HINTS ${_pplib8_search_hints})

set(HAVE_SDL3 OFF)
set(HAVE_SDL2 OFF)
set(HAVE_SDL3_GPU_RENDERER ${PPLTK_SDL3_GPU_RENDERER})

set(_ppltk_sdl_targets "")

if(PPLTK_ENABLE_SDL3)
    find_package(SDL3 CONFIG REQUIRED)
    set(HAVE_SDL3 ON)
    list(APPEND _ppltk_sdl_targets SDL3::SDL3)
endif()

if(PPLTK_ENABLE_SDL2)
    find_package(SDL2 CONFIG REQUIRED)
    set(HAVE_SDL2 ON)
    if(TARGET SDL2::SDL2)
        list(APPEND _ppltk_sdl_targets SDL2::SDL2)
    endif()
endif()

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ppltk_config.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/include/ppltk_config.h"
    @ONLY
)

file(GLOB_RECURSE PPLTK_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(ppltk STATIC ${PPLTK_SOURCES})
add_library(ppltk::ppltk ALIAS ppltk)

target_include_directories(ppltk
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(ppltk
    PUBLIC
        pplib::core
        pplib::grafix
        ${_ppltk_sdl_targets}
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(ppltk PRIVATE -Wall)
endif()

if(PPLTK_BUILD_DEMO)
    add_executable(ppltk_demo
        demo/main.cpp
    )
    set_target_properties(ppltk_demo PROPERTIES
        OUTPUT_NAME ppltk
    )
    target_link_libraries(ppltk_demo PRIVATE ppltk::ppltk)
    if(WIN32)
        target_link_options(ppltk_demo PRIVATE -mwindows)
    endif()
endif()

install(TARGETS ppltk
    EXPORT ppltkTargets
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
)

install(DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/include/ppltk_config.h"
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

install(EXPORT ppltkTargets
    FILE ppltkTargets.cmake
    NAMESPACE ppltk::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/ppltk"
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/ppltkConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/ppltkConfig.cmake"
    INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/ppltk"
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/ppltkConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/ppltkConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/ppltkConfigVersion.cmake"
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/ppltk"
)
