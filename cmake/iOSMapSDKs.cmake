# Supply directories containing the extracted device/simulator .framework slices.
# These directories must also contain each SDK's dependent frameworks.
set(HUXERUI_BAIDUMAP_IOS_FRAMEWORK_DIRS "" CACHE STRING "Semicolon-separated map SDK framework directories")
set(HUXERUI_BAIDUMAP_IOS_EXTRA_LIBRARIES "" CACHE STRING "Additional vendor static libraries, such as Baidu thirdlibs")
target_compile_options(huxerui_baidumap PRIVATE "$<$<COMPILE_LANGUAGE:OBJCXX>:-fobjc-arc>")
set_target_properties(huxerui_baidumap PROPERTIES OBJCXX_STANDARD 20 OBJCXX_STANDARD_REQUIRED ON)
target_link_libraries(huxerui_baidumap PRIVATE
    "-framework UIKit" "-framework CoreLocation" "-framework QuartzCore"
    "-framework SystemConfiguration" "-framework CoreTelephony" "-framework Security"
    "-framework CoreGraphics" "-framework CoreText" "-framework AVFAudio" "-framework OpenGLES" "-framework Metal" "-framework MetalKit"
    "-framework GLKit" "-framework CoreMotion" "-framework Accelerate" z sqlite3)
target_link_options(huxerui_baidumap PUBLIC "LINKER:-ObjC")
if(HUXERUI_BAIDUMAP_IOS_EXTRA_LIBRARIES)
    target_link_libraries(huxerui_baidumap PRIVATE ${HUXERUI_BAIDUMAP_IOS_EXTRA_LIBRARIES})
endif()
foreach(_dir IN LISTS HUXERUI_BAIDUMAP_IOS_FRAMEWORK_DIRS)
    target_compile_options(huxerui_baidumap PRIVATE "-F${_dir}")
    target_link_options(huxerui_baidumap PUBLIC "SHELL:-F\"${_dir}\"")
endforeach()
foreach(_framework IN ITEMS BaiduMapAPI_Base BaiduMapAPI_Map)
    find_library(_baidumap_${_framework} NAMES ${_framework} PATHS ${HUXERUI_BAIDUMAP_IOS_FRAMEWORK_DIRS} REQUIRED)
    target_link_libraries(huxerui_baidumap PRIVATE "${_baidumap_${_framework}}")
endforeach()
