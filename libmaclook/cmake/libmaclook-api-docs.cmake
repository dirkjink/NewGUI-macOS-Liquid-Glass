# Copyright 2026, The NewGUI Authors. All rights reserved.
# Distributed under the terms of the MIT License.
# SPDX-License-Identifier: MIT

# API reference of libmaclook with Doxygen, after the cmake-canonical
# template's libhello-api-docs.cmake: the target libmaclook_api_docs writes
# HTML to <build>/api/html. Input are the public headers, the generated
# version.hpp in the build directory included, and the main page in
# docs/libmaclook.dox. Every Doxygen warning fails the target, an
# undocumented element of the public API included, so the reference stays
# complete (CONVENTION.md of the template, section 8). Included by the
# package's CMakeLists.txt with LIBMACLOOK_BUILD_API_DOCS.

find_package(Doxygen 1.9.8 REQUIRED)

set(DOXYGEN_PROJECT_NAME "libmaclook")
set(DOXYGEN_PROJECT_NUMBER "${PROJECT_VERSION}")
set(DOXYGEN_PROJECT_BRIEF "${PROJECT_DESCRIPTION}")
set(DOXYGEN_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/api")
set(DOXYGEN_GENERATE_LATEX NO)
# Include paths as a consumer writes them: <libmaclook/mac_look.hpp>.
set(DOXYGEN_FULL_PATH_NAMES YES)
set(DOXYGEN_STRIP_FROM_PATH "${PROJECT_SOURCE_DIR}" "${PROJECT_BINARY_DIR}")
set(DOXYGEN_STRIP_FROM_INC_PATH ${DOXYGEN_STRIP_FROM_PATH})
set(DOXYGEN_RECURSIVE YES)
set(DOXYGEN_FILE_PATTERNS "*.hpp" "*.dox")
# Not part of the supported API: the internal headers (never installed) and
# the implementation details.
set(DOXYGEN_EXCLUDE "${PROJECT_SOURCE_DIR}/libmaclook/private")
set(DOXYGEN_EXCLUDE_SYMBOLS "maclook::details" "details")
set(DOXYGEN_EXTRACT_ALL NO)
set(DOXYGEN_WARN_IF_UNDOCUMENTED YES)
set(DOXYGEN_WARN_AS_ERROR FAIL_ON_WARNINGS)
set(DOXYGEN_QUIET YES)
# The export macro is noise in a signature: expanded to nothing.
set(DOXYGEN_ENABLE_PREPROCESSING YES)
set(DOXYGEN_MACRO_EXPANSION YES)
set(DOXYGEN_EXPAND_ONLY_PREDEF YES)
set(DOXYGEN_PREDEFINED "LIBMACLOOK_EXPORT=")
# Reproducible output: no generation date in the page footers, and no
# graphs, which would depend on whether Graphviz happens to be installed.
set(DOXYGEN_TIMESTAMP NO)
set(DOXYGEN_HAVE_DOT NO)

# The source directory is searched for *.hpp only: the sources and fuzz
# targets sit next to the headers (P1204R0). Of the generated headers only
# version.hpp is documented; export.hpp is written by CMake
# (GenerateExportHeader) and holds no API of its own.
doxygen_add_docs(libmaclook_api_docs
    "${PROJECT_SOURCE_DIR}/docs/libmaclook.dox"
    "${PROJECT_SOURCE_DIR}/libmaclook"
    "${PROJECT_BINARY_DIR}/libmaclook/version.hpp"
    COMMENT "Generating the libmaclook API reference with Doxygen")
