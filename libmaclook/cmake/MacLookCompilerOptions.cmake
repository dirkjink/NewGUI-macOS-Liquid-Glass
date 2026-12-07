# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT

# Common compiler settings for the targets of the macOS look, after NewGUI's
# NguiCompilerOptions.cmake (external/NewGUI/libngui/cmake).
#
#   maclook_configure_target(<target>)
#
# Sets C++23 without compiler extensions (PUBLIC for libraries, PRIVATE for
# executables and modules), with MSVC the options NewGUI's headers need to
# compile at all, and with GCC and Clang the prefix maps of reproducible
# builds. Warnings, warnings as errors, coverage and the sanitizers of the
# fuzz build come from the presets (CMakePresets.json), as in NewGUI and the
# cmake-canonical template.

function(maclook_configure_target target)
    get_target_property(type ${target} TYPE)
    if(type STREQUAL "EXECUTABLE" OR type STREQUAL "MODULE_LIBRARY")
        set(standardScope PRIVATE)
    else()
        # The public headers use C++23, so consumers need it as well.
        set(standardScope PUBLIC)
    endif()

    target_compile_features(${target} ${standardScope} cxx_std_23)
    set_target_properties(${target} PROPERTIES CXX_EXTENSIONS OFF)

    if(MSVC)
        # UTF-8 sources and string literals, __cplusplus as the standard
        # defines it, and the standard's rules instead of MSVC's extensions.
        target_compile_options(${target} PRIVATE /utf-8 /Zc:__cplusplus /permissive-)
    elseif(NOT CMAKE_CXX_FLAGS MATCHES "--coverage")
        # Reproducible builds: no absolute paths in the objects (e.g. in
        # __FILE__ or debug information). The package sets these itself, as
        # NewGUI does, so that they also hold when an application adds the
        # look with add_subdirectory() and its own flags. Besides the sources,
        # the debug information records the build directory and vcpkg's
        # headers. Left out of a coverage build: the map also rewrites the
        # paths in the coverage notes, and gcovr could no longer find the
        # sources.
        target_compile_options(${target} PRIVATE
            "-ffile-prefix-map=${PROJECT_SOURCE_DIR}/="
            "-ffile-prefix-map=${CMAKE_BINARY_DIR}=build")
        if(VCPKG_INSTALLED_DIR)
            target_compile_options(${target} PRIVATE
                "-ffile-prefix-map=${VCPKG_INSTALLED_DIR}=vcpkg_installed")
        endif()
    endif()
endfunction()
