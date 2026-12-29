#pragma once

#include "aengine/render/render_pipeline.h"

namespace aengine::render {

class DefaultRenderPipeline final : public RenderPipeline {
public:
  bool create(RenderPipelineInit &init) override;
  void destroy() override;

  void renderFrame(RenderPipelineContext &context) override;
};

}
