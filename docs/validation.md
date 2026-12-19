# Validation

These checks used Windows, MSVC, HuxerUI 0.8.0, and CMake 3.31.8.

| Check | Result |
| --- | --- |
| Standalone model tests without the HuxerUI SDK (`cmake -S tests -B build-model`) | Passed |
| Windows Release library and independent preview | Built successfully |
| Model, property encoding, and events | Both CTest targets passed |
| Android Java adapter | Debug AAR built successfully |
| Android arm64-v8a preview | Debug APK built successfully. The library graph contains only `HuxerUI::BaiduMap`. |
| Temporary app using both map libraries | Linked on Windows and Android |
| Windowless preview on Windows | Verified the platform notice and mount controls in light and dark themes at widths of 390 and 1080 logical pixels. |
| Preview language | With the system locale set to `zh-CN`, the preview opened in English. Switching to Simplified Chinese and back preserved the mount toggle and consent checkbox in all four theme and width combinations. |

Android builds used JDK 17, API 36, NDK 29.0.14206865, Gradle 8.13, and AGP 8.13.2. No live API key was used. D8 reported stack map table warnings for the Baidu dependency `common-1.0.43`. The debug build succeeded.

iOS checks covered configuration and scripts only. The adapter has yet to be compiled with Xcode. The mcpp review covered the manifest and module exports only. Follow the [device checks](../examples/preview/README.md#device-checks) to verify authentication, rendering, gestures, and lifecycle handling on a device.
