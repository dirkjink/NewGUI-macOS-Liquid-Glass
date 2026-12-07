# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT

# The library package libmaclook (P1204R0): the macOS look "mac-liquid-glass"
# for NewGUI as a library (maclook::maclook, for applications that link and
# register it) and as a look plugin (ngui-look-mac-liquid-glass, for
# LookRegistry::LoadPlugin()), its fuzz targets next to the code and its
# functional tests in tests/. Builds on its own against an installed NewGUI
# or as part of the workspace (../CMakeLists.txt), which brings NewGUI from
# the submodule external/NewGUI.
cmake_minimum_required(VERSION 3.28...4.4)

# In-source builds would drop generated headers (Version.hpp, export.hpp)
# right next to the real ones in libmaclook/libmaclook/. Checked before
# project() so it fails before compiler detection.
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not supported. Remove CMakeCache.txt "
        "and CMakeFiles/, then configure with -B <dir> or a preset.")
endif()

# Static libraries appear on a link line only as often as the linker needs
# them (CMake 3.29+): Apple's ld warns about repeated ones.
if(POLICY CMP0156)
    cmake_policy(SET CMP0156 NEW)
endif()

project(libmaclook VERSION 0.1.0
    DESCRIPTION "macOS look (Liquid Glass) for NewGUI"
    HOMEPAGE_URL "https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass"
    LANGUAGES CXX)

# Tests are on by default only when this package is the top-level project.
# A workspace (superbuild) switches them on explicitly; an application
# pulling libmaclook in via add_subdirectory/FetchContent does not.
if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
endif()
option(LIBMACLOOK_BUILD_TESTS "Build libmaclook's fuzz-regression and functional tests"
    ${PROJECT_IS_TOP_LEVEL})
option(LIBMACLOOK_BUILD_API_DOCS "Add the target libmaclook_api_docs (requires Doxygen)" OFF)
option(LIBMACLOOK_FUZZING "Build the fuzz targets as libFuzzer executables (Clang)" OFF)
if(LIBMACLOOK_FUZZING AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "LIBMACLOOK_FUZZING requires Clang (libFuzzer); use the preset fuzz "
        "with CXX=clang++")
endif()

include(GenerateExportHeader)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(MacLookCompilerOptions)

# NewGUI's core: a look draws only through the DrawContext (Canvas, Palette,
# TextSystem), so it needs no drawing backend, platform or text subsystem.
# In the workspace, and in an application that adds NewGUI with
# add_subdirectory(), the target exists already; otherwise it comes from an
# installed NewGUI (rule 8 of the cmake-canonical template's
# docs/THIRD_PARTY.md).
if(NOT TARGET ngui::ngui)
    find_package(libngui 0.1 CONFIG REQUIRED)
endif()

# --- Library target -------------------------------------------------------------------
# Target name keeps the lib prefix (unique in a workspace), the file name and
# the exported name drop it: libmaclook.a / libmaclook.so, imported as
# maclook::maclook. Position independent, as the plugin below links it into
# a shared module.
add_library(libmaclook)
add_library(maclook::maclook ALIAS libmaclook)
set_target_properties(libmaclook PROPERTIES
    OUTPUT_NAME maclook
    EXPORT_NAME maclook
    # Debug and Release installed into one prefix (multi-config) must not
    # overwrite each other: libmaclookd.a next to libmaclook.a.
    DEBUG_POSTFIX d
    VERSION ${PROJECT_VERSION}
    SOVERSION ${PROJECT_VERSION_MAJOR}
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
    POSITION_INDEPENDENT_CODE ON)

# Generated headers live in the binary tree but keep the <libmaclook/...>
# prefix.
generate_export_header(libmaclook
    BASE_NAME libmaclook
    EXPORT_FILE_NAME "${PROJECT_BINARY_DIR}/libmaclook/export.hpp")
configure_file(libmaclook/Version.hpp.in "${PROJECT_BINARY_DIR}/libmaclook/Version.hpp" @ONLY)

# The look's sources, compiled into the library and, once more, into the
# plugin below.
set(libmaclook_sources
    libmaclook/MacControlLook.cpp
    libmaclook/MacPalette.cpp
    libmaclook/MacWindowDecorator.cpp)

# All file sets are created here, in the package root, with explicit base
# dirs, so that the headers install with their <libmaclook/...> prefix.
target_sources(libmaclook
    PRIVATE
        ${libmaclook_sources}
    PUBLIC FILE_SET HEADERS
        BASE_DIRS "${PROJECT_SOURCE_DIR}"
        FILES
            libmaclook/MacLook.hpp
    # Generated headers need their own file set: base dirs of one file set
    # must not nest, and the binary dir usually sits below the source dir.
    PUBLIC FILE_SET generated TYPE HEADERS
        BASE_DIRS "${PROJECT_BINARY_DIR}"
        FILES
            "${PROJECT_BINARY_DIR}/libmaclook/export.hpp"
            "${PROJECT_BINARY_DIR}/libmaclook/Version.hpp"
    # Internal headers: usable while building, never installed.
    PRIVATE FILE_SET private TYPE HEADERS
        BASE_DIRS "${PROJECT_SOURCE_DIR}"
        FILES
            libmaclook/private/MacColors.hpp
            libmaclook/private/MacControlLook.hpp
            libmaclook/private/MacWindowDecorator.hpp)
target_link_libraries(libmaclook PUBLIC ngui::ngui)
if(NOT BUILD_SHARED_LIBS)
    target_compile_definitions(libmaclook PUBLIC LIBMACLOOK_STATIC_DEFINE)
endif()
maclook_configure_target(libmaclook)

# --- Look plugin ----------------------------------------------------------------------
# The look as a look plugin (NGUI_LOOK_PLUGIN()), for
# LookRegistry::LoadPlugin() and LoadPlugins(): ngui-look-mac-liquid-glass.so
# (.dll, under macOS .so as well). It links NewGUI statically, as every look
# plugin does, and compiles the look's sources itself rather than linking
# libmaclook: a shared libmaclook exports only the public API, not the
# MacControlLook the plugin creates. Its own code exports only the plugin's
# three functions, with its own generated export macro. Exported as maclook::plugin, so that the functional tests
# find its file in an installation as well.
add_library(libmaclook_plugin MODULE libmaclook/MacLookPlugin.cpp ${libmaclook_sources})
add_library(maclook::plugin ALIAS libmaclook_plugin)
target_include_directories(libmaclook_plugin PRIVATE
    "${PROJECT_SOURCE_DIR}" "${PROJECT_BINARY_DIR}")
# Its own export macro, LIBMACLOOK_PLUGIN_EXPORT (libmaclook/MacLookPlugin.cpp),
# for the plugin's three functions; not installed, as no one includes the
# plugin's headers. The look's sources in it export nothing: for them it is
# a static build of libmaclook (LIBMACLOOK_STATIC_DEFINE).
generate_export_header(libmaclook_plugin
    BASE_NAME libmaclook_plugin
    EXPORT_FILE_NAME "${PROJECT_BINARY_DIR}/libmaclook/private/plugin_export.hpp")
target_compile_definitions(libmaclook_plugin PRIVATE LIBMACLOOK_STATIC_DEFINE)
target_link_libraries(libmaclook_plugin PRIVATE ngui::ngui)
set_target_properties(libmaclook_plugin PROPERTIES
    OUTPUT_NAME ngui-look-mac-liquid-glass
    EXPORT_NAME plugin
    PREFIX ""
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
maclook_configure_target(libmaclook_plugin)

# --- Tests ----------------------------------------------------------------------------
if(BUILD_TESTING AND LIBMACLOOK_BUILD_TESTS)
    set(libmaclook_tests ON)
else()
    set(libmaclook_tests OFF)
endif()

# --- Fuzz targets ---------------------------------------------------------------------
# A fuzz target (<Name>.fuzz.cpp next to the code, libmaclook/tests/README.md)
# defines its body with MACLOOK_FUZZ_TARGET and checks the invariants of the
# code under test. fuzz/LibFuzzerMain.cpp turns it into libFuzzer's entry
# point. It is built one of two ways:
# - regression, in every test run and with any compiler: linked with
#   fuzz/regression_main.cpp, it replays the empty input and its corpus
#   fuzz/corpus/<target>/ (static and shared: the targets use the public API
#   only);
# - with LIBMACLOOK_FUZZING (Clang, preset "fuzz"): a libFuzzer executable,
#   run by the nightly Fuzz workflow.
# libmaclook/MacControlLook.fuzz.cpp -> target libmaclook.MacControlLook.fuzz
function(libmaclook_add_fuzz_target source)
    string(REGEX REPLACE "\\.cpp$" "" name "${source}")
    string(REPLACE "/" "." name "${name}")
    if(LIBMACLOOK_FUZZING)
        add_executable(${name} ${source} fuzz/LibFuzzerMain.cpp)
        target_link_options(${name} PRIVATE -fsanitize=fuzzer)
    elseif(libmaclook_tests)
        add_executable(${name} ${source} fuzz/LibFuzzerMain.cpp fuzz/regression_main.cpp)
        add_test(NAME ${name} COMMAND ${name} "${PROJECT_SOURCE_DIR}/fuzz/corpus/${name}")
    else()
        return()
    endif()
    target_link_libraries(${name} PRIVATE libmaclook)
    target_include_directories(${name} PRIVATE "${PROJECT_SOURCE_DIR}/fuzz")
    maclook_configure_target(${name})
endfunction()

# The targets are found by their file name; the Fuzz workflow finds them the
# same way.
file(GLOB libmaclook_fuzz_sources RELATIVE "${PROJECT_SOURCE_DIR}" CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/libmaclook/*.fuzz.cpp")
foreach(source IN LISTS libmaclook_fuzz_sources)
    libmaclook_add_fuzz_target(${source})
endforeach()

# --- API reference --------------------------------------------------------------------
if(LIBMACLOOK_BUILD_API_DOCS)
    include(cmake/libmaclook-api-docs.cmake)
endif()

# --- Installation and package export --------------------------------------------------
# The library with its public headers, and the plugin next to it (loaded,
# not linked: its target only names the file). A module has a default
# destination only since CMake 4.5, hence LIBRARY DESTINATION.
install(TARGETS libmaclook libmaclook_plugin EXPORT libmaclook-targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    FILE_SET HEADERS
    FILE_SET generated)
install(EXPORT libmaclook-targets
    NAMESPACE maclook::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libmaclook)
configure_package_config_file(cmake/libmaclook-config.cmake.in
    "${PROJECT_BINARY_DIR}/libmaclook-config.cmake"
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libmaclook)
write_basic_package_version_file("${PROJECT_BINARY_DIR}/libmaclook-config-version.cmake"
    COMPATIBILITY SameMajorVersion)
install(FILES
        "${PROJECT_BINARY_DIR}/libmaclook-config.cmake"
        "${PROJECT_BINARY_DIR}/libmaclook-config-version.cmake"
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/libmaclook)

# --- Functional tests -----------------------------------------------------------------
if(libmaclook_tests)
    add_subdirectory(tests)
endif()
