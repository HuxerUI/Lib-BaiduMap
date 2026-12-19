# BaiduMap Preview

[English](README.md)

示例展示百度地图的视角、图层、手势、覆盖物和事件。请在本目录执行命令，并先设置 `HUXERUI_HOME`。密钥应与示例的应用标识 `org.huxerui.lib.baidumap.preview` 和实际签名匹配。

## 界面语言

每次启动时默认显示英文。点击右上角的「简体中文」切换为中文，点击「English」切回英文。切换语言会更新示例控件、标记和状态提示，底图地名及 SDK 返回的消息由地图厂商控制。

## Android

设置环境变量 `BAIDU_ANDROID_API_KEY`，或将 `baidu.apiKey=YOUR_BAIDU_ANDROID_KEY` 写入 Git 忽略的 `platform/android/local.properties`。环境变量优先。

```sh
huxerui build android --abi arm64-v8a
huxerui run android --abi arm64-v8a
```

## iOS

在 macOS 上，将 `platform/ios/Config/Local.xcconfig.example` 复制为同目录的 `Local.xcconfig`。填写开发团队、`HUXERUI_HOME` 和 `BAIDU_IOS_API_KEY`。将 `HUXERUI_BAIDUMAP_IOS_FRAMEWORK_DIRS` 指向匹配架构的框架目录，`HUXERUI_BAIDUMAP_IOS_RESOURCE_DIRS` 指向包含 `mapapi.bundle` 的目录。额外静态库通过 `HUXERUI_BAIDUMAP_IOS_EXTRA_LIBRARIES` 指定。

```sh
huxerui build ios
huxerui run ios
```

## 桌面预览

运行 `huxerui run windows`、`huxerui run macos` 或 `huxerui run linux`。桌面预览显示工具栏和平台提示。

## 设备验收

- 未授权时不创建地图。确认同意后，检查天安门的 `BD-09` 坐标、缩放、卫星图、路况、标记和折线。
- 拖动地图后切换路况和覆盖物，确认视角保留。点击、长按及标记点击应更新状态栏。
- 卸载后重新挂载，再切换应用前后台，检查画面、事件和资源释放。撤销同意后应卸载地图。
- 缺少密钥时应显示配置错误。通过 SDK 日志和实际地图内容确认鉴权结果。
