#pragma once

#include <huxerui/baidumap.h>

namespace huxerui::baidumap::detail {

inline constexpr char map_type[] = "huxerui.baidumap/MapView";

struct MapProperties {
  MapOptions options;

  static PlatformPayload Encode(const MapProperties& properties);

  bool operator==(const MapProperties&) const = default;
};

} // namespace huxerui::baidumap::detail
