# Baidu Maps API conventions

The `huxerui::baidumap` namespace defines the map options, events, and installation hook. `Install` registers `huxerui.baidumap/MapView`. `IsSupported()` reports whether the current build includes the platform adapter.

The host app passes three facts in `PrivacyConsent`. It must have shown the privacy policy, included the terms for Baidu Maps, and obtained the user's consent before mounting a map.

## Camera and overlays

- `MapOptions::camera` requests a camera position. `MapEvents::CameraIdle` reports the position the SDK settled on. Unrelated recompositions preserve user panning. To control the camera from the app, store the event's camera in app state.
- Use BD-09 coordinates. `Coordinate` takes finite latitude and longitude values in that order. Latitude must be in `[-90, 90]` and longitude in `[-180, 180]`. The accepted zoom range is `[3, 20]`. The SDK may constrain it further.
- Submit the full `markers` and `polylines` lists. Each ID must be nonempty and unique within its list. A polyline requires at least two points and a width in `(0, 128]` logical pixels. The adapter updates each list only when its contents change.
- `zoom_controls` applies to Android. On iOS, use HuxerUI controls to change `camera.zoom`.

## Events and lifecycle

Handlers run on the UI thread. References remain valid for the duration of the callback. Copy any values you need later. `Clicked` and `LongPressed` report a coordinate, and `MarkerClicked` reports the marker ID supplied by the app.

Invalid arguments throw `std::invalid_argument`. Initialization failures emit `Failed`. Fix the configuration and remount the view to retry. `Loaded` indicates that the view finished loading. Verify online service authentication separately.

Unmount the map when the user withdraws consent. Unmounting removes the view and stops event delivery. Process-wide SDK managers may remain active.
