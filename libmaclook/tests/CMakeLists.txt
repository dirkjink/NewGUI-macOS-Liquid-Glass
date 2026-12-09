# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT

# Functional tests of libmaclook: they use the public API, the plugin and
# NewGUI's test kit only. One GoogleTest executable per group
# (libmaclook-tests.<group>, README.md). Built in-tree (via add_subdirectory)
# or standalone against an installed libmaclook and an installed NewGUI with
# its test kit, Skia and Blend2D:
#   cmake -S libmaclook/tests -B build/tests -DCMAKE_PREFIX_PATH=<install-prefix>
cmake_minimum_required(VERSION 3.28...4.4)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_CURRENT_BINARY_DIR)
    message(FATAL_ERROR "In-source builds are not supported. Remove CMakeCache.txt "
        "and CMakeFiles/, then configure with -B <dir> or a preset.")
endif()
project(libmaclook-tests LANGUAGES CXX)

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
    list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../cmake")
    include(MacLookCompilerOptions)
endif()
# In-tree the aliases already exist; standalone they come from the package.
if(NOT TARGET maclook::maclook)
    find_package(libmaclook 0.1 CONFIG REQUIRED)
endif()
find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

# The measurements of macOS the tests compare with: the reference images in
# mac-reference/ at the root of the repository.
get_filename_component(referenceDir "${CMAKE_CURRENT_SOURCE_DIR}/../../mac-reference" ABSOLUTE)

# libmaclook_tests_add(<group> SOURCES <source>... [LIBRARIES <lib>...]): the
# executable libmaclook-tests.<group> with the test kit's main and Skia, which
# renders the look as NewGUI's default backend does. Image snapshots (NewGUI's
# test kit): the references go under snapshots/, failed comparisons leave
# their reports in <build>/snapshot-report (a CI artifact).
function(libmaclook_tests_add group)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "SOURCES;LIBRARIES")
    set(target libmaclook-tests.${group})
    add_executable(${target} ${arg_SOURCES})
    target_link_libraries(${target} PRIVATE
        maclook::maclook
        ngui::skia
        ngui::testkit_main
        ${arg_LIBRARIES})
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_compile_definitions(${target} PRIVATE
        MACLOOK_PLUGIN_FILE="$<TARGET_FILE:maclook::plugin>"
        MACLOOK_REFERENCE_DIR="${referenceDir}")
    # The plugin the test LoadsAsLookPlugin loads, built before the tests
    if(TARGET libmaclook_plugin)
        add_dependencies(${target} libmaclook_plugin)
    endif()
    maclook_configure_target(${target})
    gtest_discover_tests(${target}
        EXTRA_ARGS
            "--snapshot-dir=${CMAKE_CURRENT_SOURCE_DIR}/snapshots"
            "--snapshot-report-dir=${CMAKE_BINARY_DIR}/snapshot-report"
        PROPERTIES TIMEOUT 120)
endfunction()

# The look itself: its identity, the plugin, the palette, and every control
# in the macOS style against the reference images and its snapshots.
libmaclook_tests_add(look
    SOURCES
        look/accent_test.cpp
        look/box_test.cpp
        look/button_test.cpp
        look/check_box_test.cpp
        look/color_well_test.cpp
        look/list_test.cpp
        look/mac_look_test.cpp
        look/menu_test.cpp
        look/metrics_test.cpp
        look/palette_test.cpp
        look/pop_up_test.cpp
        look/scroll_bar_test.cpp
        look/slider_test.cpp
        look/switch_stepper_test.cpp
        look/tab_test.cpp
        look/text_field_test.cpp
        look/window_frame_test.cpp
        support/reference.hpp)

# The look on NewGUI's second backend: every drawing method rendered with
# Skia and with Blend2D.
libmaclook_tests_add(blend2d
    SOURCES
        blend2d/cross_backend_test.cpp
    LIBRARIES
        ngui::blend2d)
