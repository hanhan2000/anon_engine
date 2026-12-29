#pragma once

#include "aengine/render/blur_pass.h"
#include "aengine/render/composite_pass.h"
#include "aengine/render/layer_composite_pass.h"
#include "aengine/render/screen_distortion_pass.h"
#include "aengine/render/view_renderer.h"
#include "aengine/render/anti_aliasing_pipeline.h"

#include <cstddef>
#include <memory>
#include <vector>

namespace aengine::render {

class DefaultViewRenderer final : public ViewRenderer {
private:
  struct FeatureEntry {
    RenderFeatureStage stage;
    std::unique_ptr<RenderFeature> feature;
  };

  ViewRendererDesc desc;
  CompositePass compositePass;
  BlurPass blurPass;
  ScreenDistortionPass screenDistortionPass;
  LayerCompositePass layerCompositePass;
  AntiAliasingPipeline antiAliasing;
  std::vector<FeatureEntry> features;

  void applyFeatures(RenderFeatureStage stage, RenderViewContext &context,
                     const ViewLayerPacket *layer, std::size_t layerIndex,
                     RenderGraph::TextureHandle &color,
                     const RenderResources &resources);

public:
  explicit DefaultViewRenderer(ViewRendererDesc desc = {});
  ~DefaultViewRenderer() override;

  bool create(ViewRendererInit &init) override;
  void destroy() override;

  RenderGraph::TextureHandle renderView(RenderViewContext &context) override;
};

}
