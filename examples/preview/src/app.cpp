#include <app_resources.h>
#include <huxerui/huxerui.h>
#include <huxerui/baidumap.h>

#include <algorithm>
#include <string>
#include <utility>

namespace baidumap_preview {

using namespace huxerui;
using namespace huxerui::baidumap;

namespace labels = app::strings;

constexpr Coordinate landmark{39.91542, 116.40387};

[[huxerui::composable]]
View AppContent(State<bool> chinese) {
  auto camera = UseState(CameraPosition{landmark, 14});
  auto consent = UseState(false);
  auto visible = UseState(true);
  auto satellite = UseState(false);
  auto traffic = UseState(false);
  auto markers = UseState(true);
  auto gestures = UseState(true);
  auto status = UseState(StringVariant{labels::hint});
  const auto& theme = UseTheme();

  View content = Text(labels::consent_required);
  if (!IsSupported()) {
    content = Column {
      Text(labels::unsupported, TextRole::Title),
      Text(labels::mobile_hint),
    }.With(Padding(24.0F), Spacing(12.0F));
  } else if (consent && visible) {
    MapOptions options;
    options.camera = camera;
    options.type = satellite ? MapType::Satellite : MapType::Standard;
    options.traffic_enabled = traffic;
    options.gestures_enabled = gestures;
    options.privacy = {true, true, true};
    if (markers) {
      const Coordinate north{landmark.latitude + 0.008, landmark.longitude};
      const Coordinate turn{landmark.latitude + 0.004, landmark.longitude + 0.004};
      options.markers = {
          {"landmark", landmark, UseString(labels::landmark), "BD-09"},
          {"north", north, UseString(labels::north), UseString(labels::marker)},
      };
      options.polylines = {
          {"walk", {landmark, turn, north}, 5, 0xFF2563EB},
      };
    }

    content = MapView(std::move(options))
        .On<MapEvents::Loaded>([status] { status = StringVariant{labels::loaded}; })
        .On<MapEvents::Clicked>([status](const CoordinateEvent& event) {
          status = StringVariant::Format(
              labels::tapped,
              std::to_string(event.coordinate.latitude),
              std::to_string(event.coordinate.longitude)
          );
        })
        .On<MapEvents::LongPressed>([status](const CoordinateEvent& event) {
          status = StringVariant::Format(
              labels::long_pressed,
              std::to_string(event.coordinate.latitude),
              std::to_string(event.coordinate.longitude)
          );
        })
        .On<MapEvents::CameraIdle>([camera](const CameraEvent& event) {
          // Preserve the latest platform camera when toolbar actions change zoom.
          camera = CameraPosition{event.camera.center, std::clamp(event.camera.zoom, 3.0, 20.0)};
        })
        .On<MapEvents::MarkerClicked>([status](const std::string& id) {
          status = StringVariant::Format(labels::marker_clicked, id);
        })
        .On<MapEvents::Failed>([status](const MapError& error) {
          status = StringVariant::Format(labels::failed, error.code, error.message);
        });
  } else if (!visible) {
    content = Text(labels::unmounted);
  }

  const StringVariant& status_text = status;
  return Column {
    Row {
      Text(labels::app_name, TextRole::Title).With(Grow{}),
      Button(labels::switch_language)
          .OnClick([chinese] { chinese = !chinese; })
          .Key("language"),
    }.With(Spacing(8.0F), CrossAlign(CrossAxisAlignment::Center)),
    Text(labels::coordinates),
    Flow {
      Button(labels::zoom_in)
          .OnClick([camera] {
            camera.Update([](CameraPosition& position) {
              position.zoom = std::min(20.0, position.zoom + 1.0);
            });
          }),
      Button(labels::zoom_out)
          .OnClick([camera] {
            camera.Update([](CameraPosition& position) {
              position.zoom = std::max(3.0, position.zoom - 1.0);
            });
          }),
      Button(labels::recenter)
          .OnClick([camera] { camera = CameraPosition{landmark, 14}; }),
      Button(visible ? labels::unmount : labels::mount)
          .OnClick([visible] { visible = !visible; }),
    }.With(Spacing(8.0F)),
    Flow {
      Checkbox(labels::satellite, satellite)
          .OnChanged([satellite](bool value) { satellite = value; }),
      Checkbox(labels::traffic, traffic)
          .OnChanged([traffic](bool value) { traffic = value; }),
      Checkbox(labels::overlays, markers)
          .OnChanged([markers](bool value) { markers = value; }),
      Checkbox(labels::gestures, gestures)
          .OnChanged([gestures](bool value) { gestures = value; }),
    }.With(Spacing(12.0F)),
    Text::Format(labels::privacy_policy, "https://lbsyun.baidu.com/index.php?title=openprivacy"),
    Checkbox(labels::consent, consent)
        .OnChanged([consent](bool value) { consent = value; })
        .Key("privacy-consent"),
    std::move(content)
        .With(Grow{}, Background{theme.colors.surface_container_low})
        .Key("map-container"),
    Text(status_text)
        .With(Foreground{theme.colors.on_surface_variant})
        .Key("status"),
  }.With(
      Padding(16.0F),
      Spacing(12.0F),
      CrossAlign(CrossAxisAlignment::Stretch),
      Background{theme.colors.background}
  );
}

View App() {
  auto chinese = UseState(false);
  auto locale = chinese ? Locale::FromLanguageTag("zh-CN") : Locale::Default();
  return MaterialTheme {
    ProvideEnvironment(std::move(locale), AppContent(chinese)),
  };
}

} // namespace baidumap_preview

const huxerui::Application application{
    baidumap_preview::App,
    {
        .window = {.title = "HuxerUI BaiduMap", .initial_size = {1080.0F, 800.0F}},
        .show_debug_overlay = false,
        .application_hooks = {huxerui::baidumap::Install},
    },
};
