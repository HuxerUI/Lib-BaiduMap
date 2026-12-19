# Lib-BaiduMap

[English](README.md)

通过 HuxerUI `PlatformView` 嵌入百度地图的原生控件。Android 使用 `TextureMapView`，iOS 使用 `BMKMapView`。桌面和 Web 上 `IsSupported()` 返回 `false`，组件显示平台提示。

支持视角、普通图和卫星图、实时路况、手势、比例尺、标记与折线。定位、POI 检索和路线规划不在本库范围内。宿主负责配置 SDK 密钥和取得用户同意。

## 接入

```cmake
huxerui_use_library(my_app
    TARGET HuxerUI::BaiduMap
    URL "https://github.com/HuxerUI/Lib-BaiduMap.git"
    COMMIT "<full-commit-sha>"
)
```

将 `<full-commit-sha>` 替换为该库的完整提交 SHA。若使用发布标签，请将 `COMMIT "<full-commit-sha>"` 替换为 `TAG "<release-tag>"`，两者只能选一个。

在应用的 `application_hooks` 中注册 `huxerui::baidumap::Install`。注册工厂不会初始化地图 SDK。以下示例从宿主接收实际授权状态，撤销同意时应卸载地图。

```cpp
#include <huxerui/huxerui.h>
#include <huxerui/baidumap.h>

#include <string>

using namespace huxerui;

View LandmarkMap(baidumap::PrivacyConsent consent, State<std::string> status) {
  if (!consent.Granted()) {
    return Text("请先阅读并同意百度地图隐私政策。");
  }

  baidumap::MapOptions options;
  options.privacy = consent;
  options.camera = {{39.91542, 116.40387}, 14};
  options.markers = {{"landmark", options.camera.center, "天安门", "北京"}};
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

`baidumap::Coordinate` 以纬度、经度为序，使用 **BD-09**。从 `Lib-Location` 获取的 WGS-84 坐标需由应用转换。本库初始化时将百度 SDK 的全局坐标类型设为 `BD09LL`，宿主应保持该设置。标记、折线和手势事件遵循同一坐标约定。详见[接口约定（英文）](docs/interface-conventions.md)。

## Android

示例使用 JDK 17、API 36、NDK `29.0.14206865`，最低 API 23。`platform/android` 通过 Gradle 引入 `com.baidu.lbsyun:BaiduMapSDK_Map:8.2.0`，可用 `huxeruiBaiduMapVersion` 覆盖版本。单独分发本地 AAR 时，宿主还需声明该 Maven 依赖并保留混淆规则。

在应用 Manifest 的 `<application>` 内配置与包名、签名匹配的密钥。

```xml
<meta-data android:name="com.baidu.lbsapi.API_KEY" android:value="YOUR_BAIDU_ANDROID_KEY" />
```

百度基础 AAR 自带 `libc++_shared.so`。示例在应用模块中合并重复的运行库，发布前请确认最终 APK 使用宿主 NDK 的版本。

```groovy
android {
    packaging { jniLibs { pickFirsts += ["**/libc++_shared.so"] } }
}
```

## iOS

最低 iOS 15。为设备或模拟器提供匹配架构的 `BaiduMapAPI_Base.framework` 和 `BaiduMapAPI_Map.framework`。使用 CMake 变量 `HUXERUI_BAIDUMAP_IOS_FRAMEWORK_DIRS` 指定搜索目录，`HUXERUI_BAIDUMAP_IOS_EXTRA_LIBRARIES` 指定额外静态库的绝对路径，多个值用分号分隔。

在 `Info.plist` 中设置 `HuxerUIBaiduMapAPIKey`，将 `mapapi.bundle` 等所需资源放入应用，按 SDK 要求处理动态框架嵌入和签名。`Package.swift` 提供 Swift 包入口，CMake 编译 Objective-C++ 适配器。iOS 仍需在 macOS 上编译和真机验收。

## 构建与验证

配置 `HUXERUI_HOME` 后，在库根目录执行以下命令。

```sh
cmake -S . -B build -DHUXERUI_BAIDUMAP_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

在库根目录单独构建 Android 示例。

```sh
huxerui build android --config debug --abi arm64-v8a -e preview
```

示例默认显示英文，点击右上角的「简体中文」即可切换语言。

详见[示例配置](examples/preview/README.zh-CN.md)和[验证记录（英文）](docs/validation.md)。

本库采用 MIT 许可证。地图 SDK 和在线服务适用百度地图的条款。参见 [Android SDK](https://lbsyun.baidu.com/docs/android?title=androidsdk%2Fguide%2Fcreate-project%2Fandroidstudio) 与 [iOS SDK](https://lbsyun.baidu.com/docs/ios?title=iossdk%2Fguide%2Fcreate-map%2Fshowmap)。
