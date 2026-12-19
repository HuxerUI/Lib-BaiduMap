#pragma once

#include <huxerui/baidumap/types.h>
#include <huxerui/app.h>
#include <huxerui/platform_registry.h>
#include <huxerui/view.h>

#include <string>
#include <string_view>

namespace huxerui::baidumap {

/// Location of a tap or long press in the same coordinate system as the map.
struct CoordinateEvent {
  Coordinate coordinate; ///< Point under the gesture, independent of the platform view.

  bool operator==(const CoordinateEvent&) const = default;

  /// Decodes the gesture location from a platform event payload.
  static CoordinateEvent Decode(const PlatformPayload& payload);
};

/// Observed camera position after a platform camera movement finishes.
/// This describes the SDK's actual position, which may be clamped from the requested MapOptions::camera.
struct CameraEvent {
  CameraPosition camera; ///< Final center and zoom reported by the SDK.

  bool operator==(const CameraEvent&) const = default;

  /// Decodes the final camera position from a platform event payload.
  static CameraEvent Decode(const PlatformPayload& payload);
};

/// An operational failure emitted by a mounted platform map.
struct MapError {
  /// Adapter diagnostic identifier. Vendor authentication failures are not normalized by this value.
  std::string code;
  /// Human-readable diagnostic text. Wording and language may vary.
  std::string message;

  bool operator==(const MapError&) const = default;

  /// Decodes the error code and diagnostic message from a platform event payload.
  static MapError Decode(const PlatformPayload& payload);
};

/// Typed events bound through View::On<Event>(). Handlers run on the owning UI thread.
/// Copy callback arguments before retaining them or forwarding them to another thread.
struct MapEvents {
  /// Reports SDK map loading. This does not establish online-service authentication or successful presentation.
  struct Loaded : Event<void()> {
    static constexpr std::string_view Name = "loaded";
  };

  /// Reports the point where the user tapped the map.
  struct Clicked : Event<void(const CoordinateEvent&)> {
    static constexpr std::string_view Name = "clicked";
  };

  /// Reports a long press, with the same coordinate contract as Clicked.
  struct LongPressed : Event<void(const CoordinateEvent&)> {
    static constexpr std::string_view Name = "longPressed";
  };

  /// Reports the settled camera after user or application movement.
  /// Store the reported camera in application state to control the next camera request.
  struct CameraIdle : Event<void(const CameraEvent&)> {
    static constexpr std::string_view Name = "cameraIdle";
  };

  /// Reports Marker::id, independent of marker order, title, or the SDK's object identity.
  struct MarkerClicked : Event<void(const std::string&)> {
    static constexpr std::string_view Name = "markerClicked";
  };

  /// Reports initialization or update failure. Remount to retry failed initialization.
  /// Invalid C++ arguments throw instead of emitting Failed. Some vendor service errors remain in SDK logs.
  struct Failed : Event<void(const MapError&)> {
    static constexpr std::string_view Name = "failed";
  };
};

/// Register the Baidu Maps platform factory once through AppOptions::application_hooks.
/// The SDK is initialized only when a view is mounted with host-app consent.
/// @param context Application installation context borrowed for the duration of the call.
void Install(ApplicationContext& context);

/// Reports whether this build includes a platform backend for Baidu Maps.
/// Does not inspect API keys, service authorization, connectivity, or device graphics capabilities.
bool IsSupported() noexcept;

/// Embeds a Baidu Maps control in a HuxerUI PlatformView. Give the view a bounded frame or Grow.
/// The adapter updates the camera and each overlay list only when the corresponding input changes.
/// Unmounting removes listeners and suppresses queued events. Process-wide SDK managers may remain active.
/// @param options Map configuration including consent obtained by the host.
/// @return The platform map view, or explanatory text on unsupported platforms.
/// @throws std::invalid_argument For invalid options, or for missing consent on a supported platform.
/// @throws std::logic_error When mounting a supported map without registering Install.
/// @code{.cpp}
/// View PlaceMap(MapOptions options, State<std::string> selection) {
///   return MapView(options)
///       .On<MapEvents::MarkerClicked>([selection](const std::string& id) { selection = id; })
///       .With(Frame{.height = 400.0F});
/// }
/// @endcode
View MapView(MapOptions options = {});

} // namespace huxerui::baidumap
