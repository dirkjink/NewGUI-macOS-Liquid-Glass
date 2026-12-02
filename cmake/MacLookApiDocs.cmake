# The code reference with Doxygen, after NewGUI's NguiApiDocs.cmake: the
# target maclook_api_docs writes HTML to <build>/api/html. It covers the
# public header (include/), the look's sources (src/) and docs/api (main
# page). Every Doxygen warning fails the target.

find_package(Doxygen 1.9.8 REQUIRED)

set(DOXYGEN_PROJECT_NAME "macOS-Look für NewGUI")
set(DOXYGEN_PROJECT_BRIEF "${PROJECT_DESCRIPTION}")
set(DOXYGEN_PROJECT_NUMBER "${PROJECT_VERSION}")
set(DOXYGEN_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/api")
set(DOXYGEN_GENERATE_LATEX NO)
set(DOXYGEN_FULL_PATH_NAMES YES)
set(DOXYGEN_STRIP_FROM_PATH "${PROJECT_SOURCE_DIR}")
set(DOXYGEN_STRIP_FROM_INC_PATH "${PROJECT_SOURCE_DIR}/include")
set(DOXYGEN_RECURSIVE YES)
set(DOXYGEN_FILE_PATTERNS "*.h" "*.cpp" "*.dox")
set(DOXYGEN_EXTRACT_ALL YES)
set(DOXYGEN_EXTRACT_PRIVATE YES)
set(DOXYGEN_EXTRACT_STATIC YES)
set(DOXYGEN_SOURCE_BROWSER YES)
set(DOXYGEN_WARN_IF_UNDOCUMENTED NO)
set(DOXYGEN_WARN_IF_DOC_ERROR YES)
set(DOXYGEN_WARN_AS_ERROR FAIL_ON_WARNINGS)
set(DOXYGEN_QUIET YES)
set(DOXYGEN_TAB_SIZE 4)
# No Graphviz graphs: the same pages whether dot is installed or not.
set(DOXYGEN_HAVE_DOT NO)
# Reproducible output: no generation date in the page footers.
set(DOXYGEN_TIMESTAMP NO)
# The export macro of NGUI_LOOK_PLUGIN() is no documented element.
set(DOXYGEN_ENABLE_PREPROCESSING YES)
set(DOXYGEN_MACRO_EXPANSION YES)
set(DOXYGEN_EXPAND_ONLY_PREDEF YES)
set(DOXYGEN_PREDEFINED "NGUI_LOOK_PLUGIN(create)=")

doxygen_add_docs(maclook_api_docs
    "${PROJECT_SOURCE_DIR}/docs/api"
    "${PROJECT_SOURCE_DIR}/include"
    "${PROJECT_SOURCE_DIR}/src"
    COMMENT "Generating the code reference with Doxygen")
