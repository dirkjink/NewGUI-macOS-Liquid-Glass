# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT

# Workspace (superbuild): composes the package libmaclook with NewGUI from
# the submodule external/NewGUI. The package also builds on its own, against
# an installed NewGUI; nothing here is required by it.
cmake_minimum_required(VERSION 3.28...4.4)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not supported. Remove CMakeCache.txt "
        "and CMakeFiles/, then use a preset: cmake --preset dev")
endif()

# Static libraries appear on a link line only as often as the linker needs
# them (CMake 3.29+): Apple's ld warns about repeated ones.
if(POLICY CMP0156)
    cmake_policy(SET CMP0156 NEW)
endif()

# The workspace version is the release version: the tag vX.Y.Z and
# "version-semver" in vcpkg.json must match it (.github/workflows/release.yml,
# README.md, "Release"). The package keeps its own version in its project()
# call.
project(NewGUI-macOS-Liquid-Glass VERSION 0.1.0
    DESCRIPTION "macOS look (Liquid Glass) for NewGUI"
    HOMEPAGE_URL "https://github.com/dirkjink/NewGUI-macOS-Liquid-Glass"
    LANGUAGES CXX)

include(CTest)

# The package enables its tests by default only when top-level; in the
# workspace we want them, unless the workspace itself is added to an
# application (libmaclook/tests/embedding/look-only).
if(PROJECT_IS_TOP_LEVEL)
    set(LIBMACLOOK_BUILD_TESTS ON)
endif()

# --- NewGUI (external/NewGUI) ---------------------------------------------------------
# Once for all submodules: "+" in front means checked out at another commit
# than this checkout records, "U" a merge conflict. A warning, not an error:
# during an update of NewGUI that is intended.
find_package(Git QUIET)
if(Git_FOUND AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
    execute_process(COMMAND "${GIT_EXECUTABLE}" submodule status --recursive
        WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
        OUTPUT_VARIABLE submoduleStatus ERROR_QUIET)
    if(submoduleStatus MATCHES "(^|\n)[+U]")
        message(WARNING "A submodule is not at the recorded commit:\n"
            "${submoduleStatus}Unless you are updating it, run: "
            "git submodule update --init --recursive")
    endif()
endif()

# An application that adds this workspace and has NewGUI already keeps its
# own (libmaclook/tests/embedding). Otherwise the workspace brings NewGUI's
# package libngui and switches on only what the look's tests need: the test
# kit, Skia to render the look and Blend2D for the comparison of the
# backends (libmaclook/tests/blend2d). The fuzz build instruments NewGUI's
# code through the preset's flags, as the look's drawing goes on into
# NewGUI's looks. Normal variables, which NewGUI's option()s take (CMP0077),
# and only to switch on: an application's choices (e.g.
# -DLIBNGUI_WITH_SKIA=ON) hold (libmaclook/tests/embedding/look-only).
# NewGUI's code is checked by NewGUI's own CI (rule 7 of the cmake-canonical
# template's docs/THIRD_PARTY.md): here it builds without warnings and
# clang-tidy, and its headers are system headers for the look.
if(NOT TARGET ngui::ngui)
    if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/external/NewGUI/libngui/CMakeLists.txt")
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/.git")
            message(FATAL_ERROR "Submodule external/NewGUI is missing. "
                "Run: git submodule update --init --recursive")
        else()
            message(FATAL_ERROR "external/NewGUI is empty: this source tree is no git "
                "checkout but an archive made without submodules. Use a clone or "
                "the release's source archive (README.md, \"Release\").")
        endif()
    endif()
    block()
        if(BUILD_TESTING AND LIBMACLOOK_BUILD_TESTS)
            set(LIBNGUI_BUILD_TESTKIT ON)
            set(LIBNGUI_WITH_SKIA ON)
            set(LIBNGUI_WITH_BLEND2D ON)
        endif()
        set(CMAKE_COMPILE_WARNING_AS_ERROR OFF)
        set(CMAKE_CXX_CLANG_TIDY "")
        if(MSVC)
            # /w after the preset's /W4 would draw cl's warning D9025.
            string(REGEX REPLACE "/W[0-4]" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
            string(APPEND CMAKE_CXX_FLAGS " /w")
        else()
            string(APPEND CMAKE_CXX_FLAGS " -w")
        endif()
        add_subdirectory(external/NewGUI/libngui EXCLUDE_FROM_ALL SYSTEM)
    endblock()
endif()

# --- Packages -------------------------------------------------------------------------
add_subdirectory(libmaclook)
