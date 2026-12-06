# An application without NewGUI of its own that adds only the macOS look,
# which then brings NewGUI (external/NewGUI). The application's choices of
# NewGUI's options must hold: here NewGUI's tools (NGUI_BUILD_TOOLS), which
# need only NewGUI's core, so no package manager is needed. The CI job
# "Embedding" configures it twice; nothing is built.
#
#   cmake -S tests/embedding/look-only -B build/look-only && cmake build/look-only

cmake_minimum_required(VERSION 3.27)
project(MacLookOnlyEmbedding LANGUAGES CXX)

set(NGUI_BUILD_TOOLS ON CACHE BOOL "The application builds NewGUI's tools")
add_subdirectory(../../.. maclook EXCLUDE_FROM_ALL)

foreach(target IN ITEMS maclook::look ngui::ngui ngui_hey ngui_replay)
    if(NOT TARGET ${target})
        message(FATAL_ERROR "Missing target ${target}: the look overrode the application's "
            "choice of NewGUI's options")
    endif()
endforeach()
get_property(tools CACHE NGUI_BUILD_TOOLS PROPERTY VALUE)
if(NOT tools)
    message(FATAL_ERROR "The look changed NGUI_BUILD_TOOLS in the cache to ${tools}")
endif()
message(STATUS "The look brought NewGUI with the application's options")
