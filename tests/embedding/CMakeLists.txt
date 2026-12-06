# An application that brings NewGUI and adds the macOS look, as README.md
# ("Benutzen") describes: NewGUI with add_subdirectory(), then the look. The
# look must leave the application's NewGUI as it is, also when CMake
# configures a second time (the CI job "Embedding" runs it twice).
#
# The application builds NewGUI's tools (NGUI_BUILD_TOOLS), which the look's
# own build switches off and which need only NewGUI's core, so no package
# manager is needed. Configure only; nothing is built.
#
#   cmake -S tests/embedding -B build/embedding && cmake build/embedding

cmake_minimum_required(VERSION 3.27)
project(MacLookEmbedding LANGUAGES CXX)

set(NGUI_BUILD_TOOLS ON CACHE BOOL "The application builds NewGUI's tools")
add_subdirectory(../../external/NewGUI newgui EXCLUDE_FROM_ALL)

# NewGUI's settings as the application left them
get_cmake_property(cacheVariables CACHE_VARIABLES)
list(FILTER cacheVariables INCLUDE REGEX "^NGUI_")
foreach(variable IN LISTS cacheVariables)
    set(before_${variable} "${${variable}}")
endforeach()

add_subdirectory(../.. maclook EXCLUDE_FROM_ALL)

set(changed)
foreach(variable IN LISTS cacheVariables)
    get_property(after CACHE ${variable} PROPERTY VALUE)
    if(NOT "${after}" STREQUAL "${before_${variable}}")
        list(APPEND changed "${variable}: ${before_${variable}} -> ${after}")
    endif()
endforeach()
if(changed)
    list(JOIN changed "\n  " lines)
    message(FATAL_ERROR "The look changed NewGUI's settings of the application:\n  ${lines}")
endif()
foreach(target IN ITEMS ngui_hey ngui_replay maclook::look)
    if(NOT TARGET ${target})
        message(FATAL_ERROR "Missing target ${target}")
    endif()
endforeach()
message(STATUS "The look left NewGUI's settings as the application made them")
