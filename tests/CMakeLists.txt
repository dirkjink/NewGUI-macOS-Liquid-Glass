find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

# Fuzz targets (tests/README.md): one fuzz/<Name>Fuzz.cpp per target. The
# file name is the convention the Fuzz workflow relies on as well, so the
# targets are found by it rather than listed twice.
file(GLOB fuzzTargetSources CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/fuzz/*Fuzz.cpp")

add_executable(maclook_tests
    AccentTest.cpp
    BoxTest.cpp
    ButtonTest.cpp
    CheckBoxTest.cpp
    ColorWellTest.cpp
    CrossBackendTest.cpp
    MacLookTest.cpp
    ListTest.cpp
    MenuTest.cpp
    MetricsTest.cpp
    PaletteTest.cpp
    PopUpTest.cpp
    ScrollBarTest.cpp
    SliderTest.cpp
    SwitchStepperTest.cpp
    TabTest.cpp
    TextFieldTest.cpp
    Reference.h
    WindowFrameTest.cpp
    fuzz/FuzzRegressionTest.cpp
    fuzz/FuzzTarget.h
    ${fuzzTargetSources})
# NewGUI's list of every drawing method (look/LookCalls.h)
target_include_directories(maclook_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/fuzz"
    "${PROJECT_SOURCE_DIR}/external/NewGUI/tests")
target_link_libraries(maclook_tests PRIVATE
    maclook::look
    ngui::skia
    ngui::blend2d
    ngui::testkit_main)
# The plugin the test LoadsAsLookPlugin loads, built before the tests
add_dependencies(maclook_tests maclook_plugin)
target_compile_definitions(maclook_tests PRIVATE
    MACLOOK_PLUGIN_FILE="$<TARGET_FILE:maclook_plugin>"
    MACLOOK_REFERENCE_DIR="${PROJECT_SOURCE_DIR}/mac-reference"
    MACLOOK_FUZZ_CORPUS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/fuzz/corpus")
maclook_configure_target(maclook_tests)
# Image snapshots (NewGUI's test kit): the references go under
# tests/snapshots, failed comparisons leave their reports in the build
# directory, as in NewGUI and Beezer.
gtest_discover_tests(maclook_tests
    EXTRA_ARGS
        "--snapshot-dir=${CMAKE_CURRENT_SOURCE_DIR}/snapshots"
        "--snapshot-report-dir=${PROJECT_BINARY_DIR}/snapshot-report"
    PROPERTIES TIMEOUT 120)

# libFuzzer executables, one per target: maclook_fuzz_<Name>. The list goes to
# fuzz-targets.txt in the build directory, for the Fuzz workflow.
if(MACLOOK_FUZZING)
    set(fuzzTargetNames)
    foreach(source IN LISTS fuzzTargetSources)
        get_filename_component(name "${source}" NAME_WE)
        string(REGEX REPLACE "Fuzz$" "" name "${name}")
        add_executable(maclook_fuzz_${name} "${source}" fuzz/LibFuzzerMain.cpp)
        target_link_libraries(maclook_fuzz_${name} PRIVATE maclook::look)
        target_include_directories(maclook_fuzz_${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/fuzz")
        maclook_configure_target(maclook_fuzz_${name})
        target_link_options(maclook_fuzz_${name} PRIVATE -fsanitize=fuzzer)
        list(APPEND fuzzTargetNames ${name})
    endforeach()
    list(JOIN fuzzTargetNames "\n" fuzzTargetList)
    file(WRITE "${PROJECT_BINARY_DIR}/fuzz-targets.txt" "${fuzzTargetList}")
endif()
