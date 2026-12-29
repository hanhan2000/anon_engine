#include "aengine/render/anti_aliasing_pipeline.h"

#include "aengine/rhi/device.h"

#include <cstdio>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace aengine::render {

namespace {

std::uint32_t clampMsaaSamples(std::uint32_t requested,
                               std::uint32_t maxSamples) {
  if (requested <= 1 || maxSamples <= 1)
    return 1;

  std::uint32_t samples = 1;
  while (samples <= requested / 2 && samples <= maxSamples / 2)
    samples *= 2;
  return samples;
}

} // namespace

struct AntiAliasingPipeline::Impl {
  rhi::RenderDevice *device = nullptr;
  AntiAliasingRegistry *registry = nullptr;
  std::string assetRoot;
  std::unordered_map<std::string, std::unique_ptr<AntiAliasingMethod>> methods;
  std::unordered_set<std::string> warnedMethods;
  bool warnedSamples = false;

  void destroy() {
    for (auto &entry : this->methods) {
      if (entry.second != nullptr)
        entry.second->destroy();
    }
    this->methods.clear();
    this->device = nullptr;
    this->registry = nullptr;
    this->assetRoot.clear();
    this->warnedMethods.clear();
    this->warnedSamples = false;
  }

  AntiAliasingMethod *getMethod(const std::string &name) {
    const auto found = this->methods.find(name);
    if (found != this->methods.end())
      return found->second.get();
    if (this->device == nullptr || this->registry == nullptr)
      return nullptr;

    std::unique_ptr<AntiAliasingMethod> method =
        this->registry->create(name);
    if (method == nullptr) {
      this->methods.emplace(name, nullptr);
      return nullptr;
    }

    AntiAliasingMethodInit init{
        .device = *this->device,
        .assetRoot = this->assetRoot,
    };
    if (!method->create(init)) {
      method->destroy();
      this->methods.emplace(name, nullptr);
      return nullptr;
    }

    AntiAliasingMethod *raw = method.get();
    this->methods.emplace(name, std::move(method));
    return raw;
  }

  void warnMethodOnce(const std::string &name, const char *reason) {
    if (!this->warnedMethods.insert(name).second)
      return;

    std::fprintf(stderr, "AntiAliasing: %s %s，已回退\n", name.c_str(), reason);
  }
};

AntiAliasingPipeline::AntiAliasingPipeline()
    : impl(std::make_unique<Impl>()) {}

AntiAliasingPipeline::~AntiAliasingPipeline() { this->destroy(); }

bool AntiAliasingPipeline::create(rhi::RenderDevice &device,
                                  AntiAliasingRegistry &registry,
                                  const std::string &assetRoot) {
  this->destroy();
  if (this->impl == nullptr)
    return false;

  this->impl->device = &device;
  this->impl->registry = &registry;
  this->impl->assetRoot = assetRoot;
  return true;
}

void AntiAliasingPipeline::destroy() {
  if (this->impl != nullptr)
    this->impl->destroy();
}

AntiAliasingPlan
AntiAliasingPipeline::plan(const AntiAliasingConfig &config,
                           const AntiAliasingContextInfo &info) {
  AntiAliasingPlan plan;
  plan.quality = config.quality;
  if (this->impl == nullptr)
    return plan;

  const std::uint32_t maxSamples =
      this->impl->device != nullptr
          ? this->impl->device->getCaps().maxSamples
          : 1;
  const std::uint32_t requested = config.msaaSamples;
  plan.msaaSamples = clampMsaaSamples(requested, maxSamples);
  if (plan.msaaSamples != requested && !this->impl->warnedSamples) {
    this->impl->warnedSamples = true;
    std::fprintf(stderr, "AntiAliasing: MSAA 采样数 %u 收敛为 %u\n",
                 requested, plan.msaaSamples);
  }

  if (config.method.empty())
    return plan;
  if (this->impl->registry == nullptr) {
    plan.fallback = true;
    this->impl->warnMethodOnce(config.method, "未注册");
    return plan;
  }

  const AntiAliasingMethodEntry *entry =
      this->impl->registry->find(config.method);
  if (entry == nullptr) {
    plan.fallback = true;
    this->impl->warnMethodOnce(config.method, "未注册");
    return plan;
  }

  if (entry->desc.disableMsaa)
    plan.msaaSamples = 1;

  const AntiAliasingRequirements &requirements = entry->desc.requirements;
  if ((requirements.depth && !info.hasDepth) ||
      (requirements.motionVectors && !info.hasMotionVectors) ||
      (requirements.history && !info.hasHistory)) {
    plan.fallback = true;
    this->impl->warnMethodOnce(config.method, "缺少所需资源");
    return plan;
  }

  AntiAliasingMethod *method = this->impl->getMethod(config.method);
  if (method == nullptr) {
    plan.fallback = true;
    this->impl->warnMethodOnce(config.method, "初始化失败");
    return plan;
  }

  plan.method = method;
  plan.stage = entry->desc.stage;
  return plan;
}

RenderGraph::TextureHandle
AntiAliasingPipeline::apply(AntiAliasingStage stage,
                            const AntiAliasingPlan &plan,
                            AntiAliasingApplyContext &context) {
  if (plan.method == nullptr || plan.stage != stage)
    return context.color;

  context.quality = plan.quality;
  return plan.method->apply(context);
}

} // namespace aengine::render
