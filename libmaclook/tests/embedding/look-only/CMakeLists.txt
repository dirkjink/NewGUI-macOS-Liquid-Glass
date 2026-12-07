# An application without NewGUI of its own that adds the macOS look's
# workspace (the repository's root), which then brings NewGUI
# (external/NewGUI). The application's choices of
# NewGUI's options must hold: here SDL kept visible (LIBNGUI_HIDE_SDL OFF),
# a choice that needs no package manager. The CI job
# "Embedding" configures it twice; nothing is built.
#
#   cmake -S libmaclook/tests/embedding/look-only -B build/look-only && cmake build/look-only

cmake_minimum_required(VERSION 3.28)
project(MacLookOnlyEmbedding LANGUAGES CXX)

set(LIBNGUI_HIDE_SDL OFF CACHE BOOL "The application keeps SDL visible")
add_subdirectory(../../../.. maclook EXCLUDE_FROM_ALL)

foreach(target IN ITEMS maclook::maclook ngui::ngui)
    if(NOT TARGET ${target})
        message(FATAL_ERROR "Missing target ${target}: the look overrode the application's "
            "choice of NewGUI's options")
    endif()
endforeach()
get_property(hideSdl CACHE LIBNGUI_HIDE_SDL PROPERTY VALUE)
if(hideSdl)
    message(FATAL_ERROR "The look changed LIBNGUI_HIDE_SDL in the cache to ${hideSdl}")
endif()
message(STATUS "The look brought NewGUI with the application's options")
