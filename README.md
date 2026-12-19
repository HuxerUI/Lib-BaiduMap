# Lib-BaiduMap

[简体中文](README.zh-CN.md)

Lib-BaiduMap embeds Baidu Maps (百度地图) in HuxerUI apps through `PlatformView`. It uses `TextureMapView` on Android and `BMKMapView` on iOS. On desktop and Web, `IsSupported()` returns `false` and the view displays a platform notice.

Control the camera, switch between standard and satellite views, show live traffic, configure gestures and the scale bar, and draw markers and polylines. The host app supplies the API key and obtains user consent. Location, place search, and routing are outside the scope of this library.

## Integration

```cmake
huxerui_use_library(my_app
    TARGET HuxerUI::BaiduMap
    URL "https://github.com/HuxerUI/Lib-BaiduMap.git"
    COMMIT "<full-commit-sha>"
)
```

Replace `<full-commit-sha>` with the full commit SHA from this repository. To pin a release instead, replace `COMMIT "<full-commit-sha>"` with `TAG "<release-tag>"`. Specify only one of the two.

Add `huxerui::baidumap::Install` to the application's `application_hooks`. The hook registers the platform factory. The SDK initializes when the map mounts with consent. Pass the actual consent state to the view and unmount the map if the user withdraws consent.

```cpp
#include <huxerui/huxerui.h>
#include <huxerui/baidumap.h>

#include <string>

using namespace huxerui;

View LandmarkMap(baidumap::PrivacyConsent consent, State<std::string> status) {
  if (!consent.Granted()) {
    return Text("Read and accept the Baidu Maps privacy policy to load the map.");
  }

  baidumap::MapOptions options;
  options.privacy = consent;
  options.camera = {{39.91542, 116.40387}, 14};
  options.markers = {{"landmark", options.camera.center, "Tiananmen", "Beijing"}};
  return baidumap::MapView(options)
      .On<baidumap::MapEvents::Clicked>([status](const baidumap::CoordinateEvent& event) {
        status = std::to_string(event.coordinate.latitude) + ", " + std::to_string(event.coordinate.longitude);
      })
      .On<baidumap::MapEvents::Failed>([status](const baidumap::MapError& error) {
        status = error.message;
      })
      .With(Frame{.height = 400.0F});
}
```

Pass coordinates in latitude, longitude order. `baidumap::Coordinate` uses **BD-09**. Convert WGS-84 fixes from `Lib-Location` before displaying them. The adapter selects `BD09LL` when initializing Baidu Maps. Keep that process-wide setting unchanged. The same convention applies to markers, polylines, and gesture events. See the [API conventions](docs/interface-conventions.md).

## Android

The preview uses JDK 17, Android API 36, and NDK `29.0.14206865`. The minimum Android API level is 23. The Gradle module in `platform/android` depends on `com.baidu.lbsyun:BaiduMapSDK_Map:8.2.0`. Use the `huxeruiBaiduMapVersion` Gradle property to override the version. If you distribute a local AAR, declare the Maven dependency in the host app and keep the consumer rules.

Add the following entry inside `<application>` in the app manifest. Use a key registered for the app's package name and signing certificate.

```xml
<meta-data android:name="com.baidu.lbsapi.API_KEY" android:value="YOUR_BAIDU_ANDROID_KEY" />
```

The Baidu base AAR includes `libc++_shared.so`. The preview uses the following packaging rule to resolve duplicate copies. Before release, verify that the APK contains the runtime from the app’s NDK.

```groovy
android {
    packaging { jniLibs { pickFirsts += ["**/libc++_shared.so"] } }
}
```

## iOS

The minimum deployment target is iOS 15. Supply `BaiduMapAPI_Base.framework` and `BaiduMapAPI_Map.framework` for the device or simulator architecture. Set `HUXERUI_BAIDUMAP_IOS_FRAMEWORK_DIRS` to the framework search directories and `HUXERUI_BAIDUMAP_IOS_EXTRA_LIBRARIES` to absolute paths to any additional static libraries. Separate multiple entries with semicolons.

Set `HuxerUIBaiduMapAPIKey` in `Info.plist`. Include `mapapi.bundle` and any other required resources in the app. Follow the SDK's instructions for embedding and signing dynamic frameworks. `Package.swift` exposes the Swift package and CMake builds the Objective-C++ adapter. The iOS build and device behavior still need verification on macOS.

## Build and test

Set `HUXERUI_HOME` and run these commands from the library root.

```sh
cmake -S . -B build -DHUXERUI_BAIDUMAP_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Build the Android preview separately from the library root.

```sh
huxerui build android --config debug --abi arm64-v8a -e preview
```

The preview opens in English. Select **简体中文** in the upper right to switch languages.

See [preview setup](examples/preview/README.md) and [validation results](docs/validation.md).

This library uses the MIT license. The SDK and online services are subject to the terms of Baidu Maps. See the [Android SDK](https://lbsyun.baidu.com/docs/android?title=androidsdk%2Fguide%2Fcreate-project%2Fandroidstudio) and [iOS SDK](https://lbsyun.baidu.com/docs/ios?title=iossdk%2Fguide%2Fcreate-map%2Fshowmap).
