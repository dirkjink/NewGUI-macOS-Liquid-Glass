# The macOS look (Liquid Glass) for NewGUI:
#   - src: the look "mac-liquid-glass" as a static library (maclook::look, for
#     applications that register it) and as a look plugin (maclook_plugin,
#     for LookRegistry::LoadPlugin())
#   - external/NewGUI: the toolkit (git submodule)

cmake_minimum_required(VERSION 3.27)

# Static libraries appear on a link line only as often as the linker needs
# them (CMake 3.29+): Apple's ld warns about repeated ones.
if(POLICY CMP0156)
    cmake_policy(SET CMP0156 NEW)
endif()

project(MacLook
    VERSION 0.1.0
    DESCRIPTION "macOS look (Liquid Glass) for NewGUI"
    HOMEPAGE_URL "https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass"
    LANGUAGES CXX)

option(MACLOOK_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(MACLOOK_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(MACLOOK_COVERAGE "Instrument for coverage measurement (GCC and Clang)" OFF)
option(MACLOOK_BUILD_API_DOCS "Add the target maclook_api_docs (requires Doxygen)" OFF)
option(MACLOOK_FUZZING "Build the libFuzzer executables with sanitizers (Clang)" OFF)

if(MACLOOK_FUZZING AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "MACLOOK_FUZZING requires Clang (libFuzzer)")
endif()
if(MACLOOK_COVERAGE AND MSVC)
    message(FATAL_ERROR "MACLOOK_COVERAGE requires GCC or Clang")
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(MacLookCompilerOptions)

# NewGUI's core: a look draws only through the DrawContext (Canvas, Palette,
# TextSystem), so it needs no drawing backend, platform or text subsystem.
# Its tests and tools are its own; its test kit is for ours, and Skia renders
# the look in our tests (vcpkg feature tests), Blend2D for the comparison of
# the backends (tests/CrossBackendTest.cpp). The look's fuzzer follows its
# drawing into NewGUI's looks, with the sanitizers.
#
# Only when the look brings NewGUI itself, and as normal variables, which
# NewGUI's option()s take (CMP0077): an application that adds the look with
# add_subdirectory() and has NewGUI already keeps its own, and its settings
# stay as it made them (tests/embedding, the CI job "Embedding").
if(NOT TARGET ngui::ngui)
    set(NGUI_BUILD_TESTS OFF)
    set(NGUI_BUILD_TOOLS OFF)
    set(NGUI_BUILD_TESTKIT ${MACLOOK_BUILD_TESTS})
    set(NGUI_WITH_SKIA ${MACLOOK_BUILD_TESTS})
    set(NGUI_WITH_BLEND2D ${MACLOOK_BUILD_TESTS})
    set(NGUI_FUZZING ${MACLOOK_FUZZING})
    add_subdirectory(external/NewGUI EXCLUDE_FROM_ALL)
endif()

add_subdirectory(src)

if(MACLOOK_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

if(MACLOOK_BUILD_API_DOCS)
    include(MacLookApiDocs)
endif()
