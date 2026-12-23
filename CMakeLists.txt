cmake_minimum_required(VERSION 3.20)

# CMake initializes Apple deployment defaults during the first project() call.
# Explicit settings and toolchains retain ownership of their target platform.
if (CMAKE_HOST_APPLE AND (NOT CMAKE_SYSTEM_NAME OR CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        AND NOT CMAKE_TOOLCHAIN_FILE AND "$ENV{CMAKE_TOOLCHAIN_FILE}" STREQUAL ""
        AND NOT DEFINED CMAKE_OSX_DEPLOYMENT_TARGET AND "$ENV{MACOSX_DEPLOYMENT_TARGET}" STREQUAL "")
    set(CMAKE_OSX_DEPLOYMENT_TARGET "12.0" CACHE STRING "Minimum macOS deployment target")
endif ()

project(lib_baidumap VERSION 0.1.0 LANGUAGES NONE)

include("${CMAKE_CURRENT_SOURCE_DIR}/HuxerUIProject.cmake")

set(map_sources src/types.cpp src/map.cpp)
if (ANDROID)
    list(APPEND map_sources platform/android/src/main/cpp/map_android.cpp)
elseif (IOS)
    list(APPEND map_sources platform/ios/src/map_ios.mm platform/ios/src/baidu_ios.mm)
else ()
    list(APPEND map_sources src/map_unavailable.cpp)
endif ()

huxerui_add_library(huxerui_baidumap
        SOURCES ${map_sources}
        PUBLIC_INCLUDES
            "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
            "$<INSTALL_INTERFACE:include>"
)
add_library(HuxerUI::BaiduMap ALIAS huxerui_baidumap)

if (HUXERUI_LIBRARY_GRAPH_ONLY)
    return()
endif ()

target_compile_features(huxerui_baidumap PUBLIC cxx_std_20)
set_target_properties(huxerui_baidumap PROPERTIES CXX_EXTENSIONS OFF POSITION_INDEPENDENT_CODE ON)
target_include_directories(huxerui_baidumap PRIVATE src)
target_compile_options(huxerui_baidumap PRIVATE
        "$<$<CXX_COMPILER_ID:MSVC>:/utf-8;/W4;/permissive->"
        "$<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall;-Wextra;-Wpedantic>"
)

if (IOS)
    include(cmake/iOSMapSDKs.cmake)
endif ()

option(HUXERUI_BAIDUMAP_BUILD_TESTS "Build Baidu Maps tests" OFF)
if (HUXERUI_BAIDUMAP_BUILD_TESTS)
    enable_testing()

    if (TARGET HuxerUI::huxerui_static)
        set(BAIDUMAP_TEST_FRAMEWORK HuxerUI::huxerui_static)
    else ()
        set(BAIDUMAP_TEST_FRAMEWORK HuxerUI::huxerui)
    endif ()

    add_executable(baidumap_model_tests tests/model_tests.cpp)
    target_link_libraries(baidumap_model_tests PRIVATE HuxerUI::BaiduMap ${BAIDUMAP_TEST_FRAMEWORK})
    add_test(NAME baidumap.model COMMAND baidumap_model_tests)

    add_executable(baidumap_payload_tests tests/payload_tests.cpp)
    target_include_directories(baidumap_payload_tests PRIVATE src)
    target_link_libraries(baidumap_payload_tests PRIVATE HuxerUI::BaiduMap ${BAIDUMAP_TEST_FRAMEWORK})
    add_test(NAME baidumap.payload COMMAND baidumap_payload_tests)
endif ()
