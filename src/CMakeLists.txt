# The look as a static library, for applications that link it and register
# it (maclook::RegisterMacLook()). Position-independent, as the plugin below
# links it into a shared module.
add_library(maclook_look
    MacColors.h
    MacControlLook.cpp
    MacControlLook.h
    MacPalette.cpp
    MacWindowDecorator.cpp
    MacWindowDecorator.h
    "${PROJECT_SOURCE_DIR}/include/maclook/MacLook.h")
add_library(maclook::look ALIAS maclook_look)
target_include_directories(maclook_look
    PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(maclook_look PUBLIC ngui::ngui)
set_target_properties(maclook_look PROPERTIES POSITION_INDEPENDENT_CODE ON)
maclook_configure_target(maclook_look)

# The look as a look plugin (NGUI_LOOK_PLUGIN()), for
# LookRegistry::LoadPlugin() and LoadPlugins(): ngui-look-mac-liquid-glass.so (.dll,
# under macOS .so as well). It links libngui statically, as every look
# plugin does; its own code exports only the plugin's three functions.
add_library(maclook_plugin MODULE MacLookPlugin.cpp)
target_link_libraries(maclook_plugin PRIVATE maclook::look)
target_include_directories(maclook_plugin PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
set_target_properties(maclook_plugin PROPERTIES
    OUTPUT_NAME ngui-look-mac-liquid-glass
    PREFIX ""
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
maclook_configure_target(maclook_plugin)
