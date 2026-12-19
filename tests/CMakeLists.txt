cmake_minimum_required(VERSION 3.20)

if (CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(baidumap_tests LANGUAGES CXX)
    enable_testing()
endif ()

add_executable(baidumap_model_tests model_tests.cpp)
add_test(NAME baidumap.model COMMAND baidumap_model_tests)

if (NOT TARGET HuxerUI::BaiduMap)
    target_sources(baidumap_model_tests PRIVATE ../src/types.cpp)
    target_include_directories(baidumap_model_tests PRIVATE ../include)
    target_compile_features(baidumap_model_tests PRIVATE cxx_std_20)
    return()
endif ()

target_link_libraries(baidumap_model_tests PRIVATE HuxerUI::BaiduMap)

add_executable(baidumap_payload_tests payload_tests.cpp)
target_include_directories(baidumap_payload_tests PRIVATE ../src)
target_link_libraries(baidumap_payload_tests PRIVATE HuxerUI::BaiduMap)
add_test(NAME baidumap.payload COMMAND baidumap_payload_tests)
