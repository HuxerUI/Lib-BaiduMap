#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace huxerui::baidumap {

/// Base layer displayed beneath traffic and overlays.
enum class MapType {
  Standard,  ///< Road map.
  Satellite, ///< Satellite imagery.
};

/// A point in the coordinate system expected by Baidu Maps, in latitude, longitude order.
/// Use BD-09 (BD09LL). The adapter passes coordinates through without conversion.
struct Coordinate {
  double latitude = 39.909;   ///< Degrees north, in [-90, 90].
  double longitude = 116.397; ///< Degrees east, in [-180, 180].

  bool operator==(const Coordinate&) const = default;
};

/// Center and zoom of the requested or observed map viewport.
struct CameraPosition {
  Coordinate center;  ///< Point at the center of the viewport.
  double zoom = 12.0; ///< Requested zoom must be in [3, 20]. The SDK may clamp it further.

  bool operator==(const CameraPosition&) const = default;
};

/// A point annotation identified independently of its position in the marker list.
struct Marker {
  std::string id;       ///< Nonempty ID returned by MapEvents::MarkerClicked.
  Coordinate position;  ///< Anchor on the map.
  std::string title;    ///< Primary annotation text.
  std::string subtitle; ///< Secondary annotation text where supported by the SDK.

  bool operator==(const Marker&) const = default;
};

/// A path connecting an ordered sequence of at least two points.
struct Polyline {
  std::string id;                        ///< Nonempty ID unique within MapOptions::polylines.
  std::vector<Coordinate> points;        ///< Vertices in drawing order.
  double width = 5.0;                    ///< Stroke width in logical pixels, in (0, 128]. Android scales it by density.
  std::uint32_t color_argb = 0xFF2563EB; ///< Stroke color in 0xAARRGGBB format.

  bool operator==(const Polyline&) const = default;
};

/// Consent obtained by the host before mounting a Baidu Maps view.
/// Setting these fields does not present a policy or request permission.
struct PrivacyConsent {
  bool policy_shown = false;             ///< The host displayed the privacy policy.
  bool policy_contains_provider = false; ///< The policy included the terms for Baidu Maps.
  bool agreed = false;                   ///< The user accepted that policy.

  /// Returns true only when all three consent conditions hold.
  bool Granted() const noexcept {
    return policy_shown && policy_contains_provider && agreed;
  }

  bool operator==(const PrivacyConsent&) const = default;
};

/// Declarative inputs for one map. The mounted view retains a snapshot of these values.
struct MapOptions {
  /// Requested camera. Repeating the same request preserves user panning.
  CameraPosition camera;
  /// Complete marker list. Each marker must have a unique ID within this list.
  std::vector<Marker> markers;
  /// Complete polyline list. A polyline and a marker may share an ID.
  std::vector<Polyline> polylines;
  MapType type = MapType::Standard; ///< Base map layer.
  bool traffic_enabled = false;     ///< Show live traffic.
  bool gestures_enabled = true;     ///< Allow the user to move and zoom the map.
  bool zoom_controls = true;        ///< Show the SDK zoom buttons on Android. Ignored on iOS.
  bool scale_control = true;        ///< Show the map scale.
  PrivacyConsent privacy;           ///< Consent reported by the host for Baidu Maps.

  bool operator==(const MapOptions&) const = default;
};

/// Checks the camera, map type, coordinates, overlay IDs, and polyline geometry.
/// MapView checks consent separately when the platform is supported.
/// @throws std::invalid_argument If a value is out of range, non-finite, or otherwise invalid.
void Validate(const MapOptions& options);

} // namespace huxerui::baidumap
