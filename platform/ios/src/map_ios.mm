#include "map_ios_internal.h"

namespace huxerui::baidumap {
namespace {
using namespace detail;

class FailedMap final : public PlatformMap {
public:
  FailedMap(std::shared_ptr<EventSink> sink, std::string message) : sink_(std::move(sink)) {
    label_ = [UILabel new];
    label_.numberOfLines = 0;
    label_.text = String("BaiduMap: " + message);
    sink_->Emit("failed", PlatformPayload::Object{{"code", "initialization-failed"}, {"message", message}});
  }

  UIView* View() override {
    return label_;
  }

  void Update(const MapOptions&) override {}

  void Dispose() override {
    sink_->active = false;
  }

private:
  UILabel* label_;
  std::shared_ptr<EventSink> sink_;
};

} // namespace

bool IsSupported() noexcept {
  return true;
}

void Install(ApplicationContext& context) {
  using namespace detail;
  ios::PlatformViewFactory<MapProperties, PlatformMap> factory{
      .create = [](UIViewController*, const MapProperties& properties,
                   PlatformEventEmitter events) -> std::shared_ptr<PlatformMap> {
        auto sink = std::make_shared<EventSink>(std::move(events));
        if (!properties.options.privacy.Granted())
          return std::make_shared<FailedMap>(sink, "BaiduMap privacy consent is required");
        @try {
          try {
            return CreateBaiduMap(properties.options, sink);
          } catch (const std::exception& error) {
            return std::make_shared<FailedMap>(sink, error.what());
          }
        } @catch (NSException* error) {
          return std::make_shared<FailedMap>(sink, error.reason.UTF8String ?: "Map initialization failed");
        }
      },
      .view = [](const std::shared_ptr<PlatformMap>& instance) { return instance->View(); },
      .update = [](PlatformMap& instance, const MapProperties& properties) { instance.Update(properties.options); },
      .dispose = [](PlatformMap& instance) { instance.Dispose(); },
  };
  context.RegisterPlatformView<MapProperties>(map_type, std::move(factory));
}

} // namespace huxerui::baidumap
