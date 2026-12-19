#include "map_internal.h"

#include <huxerui/android/platform_registry.h>

namespace huxerui::baidumap {

bool IsSupported() noexcept {
  return true;
}

void Install(ApplicationContext& context) {
  context.RegisterPlatformView<detail::MapProperties>(
      detail::map_type,
      android::JavaPlatformViewFactory<detail::MapProperties>{
          .class_name = "org.huxerui.lib.baidumap.BaiduMapFactory",
      });
}

} // namespace huxerui::baidumap
