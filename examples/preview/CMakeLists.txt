cmake_minimum_required(VERSION 3.20)

# CMake initializes Apple deployment defaults during the first project() call.
# Explicit settings and toolchains retain ownership of their target platform.
if (CMAKE_HOST_APPLE AND (NOT CMAKE_SYSTEM_NAME OR CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        AND NOT CMAKE_TOOLCHAIN_FILE AND "$ENV{CMAKE_TOOLCHAIN_FILE}" STREQUAL ""
        AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET AND "$ENV{MACOSX_DEPLOYMENT_TARGET}" STREQUAL "")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS deployment target")
endif ()

if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(example_baidumap VERSION 0.1.0 LANGUAGES NONE)
    include("${CMAKE_CURRENT_SOURCE_DIR}/HuxerUIProject.cmake")
endif ()

file(GLOB_RECURSE APP_SOURCE_FILES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cc"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cxx"
)
if (WIN32)
    file(GLOB APP_PLATFORM_SOURCE_FILES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows/*.cc"
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/windows/*.cxx"
    )
    list(APPEND APP_SOURCE_FILES ${APP_PLATFORM_SOURCE_FILES})
elseif (APPLE AND NOT IOS)
    file(GLOB APP_PLATFORM_SOURCE_FILES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/macos/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/macos/*.cc"
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/macos/*.cxx"
    )
    list(APPEND APP_SOURCE_FILES ${APP_PLATFORM_SOURCE_FILES})
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    file(GLOB APP_PLATFORM_SOURCE_FILES CONFIGURE_DEPENDS
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/linux/*.cpp"
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/linux/*.cc"
            "${CMAKE_CURRENT_SOURCE_DIR}/platform/linux/*.cxx"
    )
    list(APPEND APP_SOURCE_FILES ${APP_PLATFORM_SOURCE_FILES})
endif ()

huxerui_add_app(example_baidumap
        SOURCES
            ${APP_SOURCE_FILES}
        BUNDLE_NAME
            "BaiduMap Preview"
        BUNDLE_IDENTIFIER
            "org.huxerui.lib.baidumap.preview"
)
huxerui_add_resources(example_baidumap
        ROOT resources
        NAMESPACE app
)

if (COMMAND huxerui_configure_project_app)
    huxerui_configure_project_app(example_baidumap)
endif ()

if (TARGET HuxerUI::BaiduMap)
    huxerui_use_library(example_baidumap TARGET HuxerUI::BaiduMap)
else ()
    huxerui_use_library(example_baidumap
            TARGET HuxerUI::BaiduMap
            PATH "${CMAKE_CURRENT_SOURCE_DIR}/../.."
    )
endif ()

if (HUXERUI_LIBRARY_GRAPH_ONLY)
    return()
endif ()
target_compile_options(example_baidumap PRIVATE "$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
