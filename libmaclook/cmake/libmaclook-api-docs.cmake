# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT

# The code reference of libmaclook with Doxygen, after NewGUI's
# libngui-api-docs.cmake: the target libmaclook_api_docs writes HTML to
# <build>/api/html. Unlike NewGUI's, it covers all of the look's code, not
# only its public API: the public header and the generated Version.hpp,
# the internal headers and the sources (libmaclook/), and the main page in
# docs/libmaclook.dox. Every Doxygen warning fails the target. Included by
# the package's CMakeLists.txt with LIBMACLOOK_BUILD_API_DOCS.

find_package(Doxygen 1.9.8 REQUIRED)

set(DOXYGEN_PROJECT_NAME "macOS look for NewGUI")
set(DOXYGEN_PROJECT_BRIEF "${PROJECT_DESCRIPTION}")
set(DOXYGEN_PROJECT_NUMBER "${PROJECT_VERSION}")
set(DOXYGEN_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/api")
set(DOXYGEN_GENERATE_LATEX NO)
# Include paths as a consumer writes them: <libmaclook/mac_look.hpp>.
set(DOXYGEN_FULL_PATH_NAMES YES)
set(DOXYGEN_STRIP_FROM_PATH "${PROJECT_SOURCE_DIR}" "${PROJECT_BINARY_DIR}")
set(DOXYGEN_STRIP_FROM_INC_PATH ${DOXYGEN_STRIP_FROM_PATH})
set(DOXYGEN_RECURSIVE YES)
set(DOXYGEN_FILE_PATTERNS "*.hpp" "*.cpp" "*.dox")
# The fuzz targets are tests, not code of the look.
set(DOXYGEN_EXCLUDE_PATTERNS "*.fuzz.cpp")
set(DOXYGEN_EXTRACT_ALL YES)
set(DOXYGEN_EXTRACT_PRIVATE YES)
set(DOXYGEN_EXTRACT_STATIC YES)
set(DOXYGEN_SOURCE_BROWSER YES)
set(DOXYGEN_WARN_IF_UNDOCUMENTED NO)
set(DOXYGEN_WARN_IF_DOC_ERROR YES)
set(DOXYGEN_WARN_AS_ERROR FAIL_ON_WARNINGS)
set(DOXYGEN_QUIET YES)
# The tab width of the sources (NewGUI's CONVENTIONS.md, section 4.5).
set(DOXYGEN_TAB_SIZE 4)
# The export macros are noise in a signature: expanded to nothing.
set(DOXYGEN_ENABLE_PREPROCESSING YES)
set(DOXYGEN_MACRO_EXPANSION YES)
set(DOXYGEN_EXPAND_ONLY_PREDEF YES)
set(DOXYGEN_PREDEFINED "LIBMACLOOK_EXPORT=" "NGUI_LOOK_PLUGIN(create)=")
# Reproducible output: no generation date in the page footers, and no
# graphs, which would depend on whether Graphviz happens to be installed.
set(DOXYGEN_TIMESTAMP NO)
set(DOXYGEN_HAVE_DOT NO)

# Of the generated headers only Version.hpp is documented; export.hpp is
# written by CMake (GenerateExportHeader) and holds no API of its own.
doxygen_add_docs(libmaclook_api_docs
    "${PROJECT_SOURCE_DIR}/docs/libmaclook.dox"
    "${PROJECT_SOURCE_DIR}/libmaclook"
    "${PROJECT_BINARY_DIR}/libmaclook/version.hpp"
    COMMENT "Generating the libmaclook code reference with Doxygen")
