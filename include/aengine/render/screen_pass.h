#pragma once

#include "aengine/render/parameter.h"
#include "aengine/render/render_graph.h"

#include <memory>
#include <string>
#include <vector>

namespace aengine::render {

class ScreenEffect;
class BlurPass;
class RenderPass;

struct ScreenPassTexture {
  std::string uniform;
  RenderGraph::TextureHandle source;
};

struct ScreenPassDraw {
  ParameterSet parameters;
};

struct ScreenPassDesc {
  RenderGraph::TextureHandle target;
  std::vector<ScreenPassTexture> textures;
  std::vector<ScreenPassDraw> draws;
  bool clear = false;
};

// 创建一个由引擎执行的全屏绘制 pass。
// 每个 draw 使用同一组纹理绑定和各自的参数；draws 为空时只执行清屏。
std::unique_ptr<RenderPass> createScreenPass(const ScreenEffect &effect,
                                             ScreenPassDesc desc);

// 创建一个转发布隆滤镜的 pass。
std::unique_ptr<RenderPass>
createBlurPass(const BlurPass &blurPass, RenderGraph::TextureHandle source,
               RenderGraph::TextureHandle target, bool horizontal);

} // namespace aengine::render
