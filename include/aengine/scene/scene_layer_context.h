#pragma once

namespace aengine::asset {
class AssetScope;
}

namespace aengine::input {
class InputContext;
}

namespace aengine::scene {

class SceneLayerStack;

class SceneLayerContext {
private:
  SceneLayerStack &stack;
  input::InputContext &input;
  asset::AssetScope &assets;

public:
  SceneLayerContext(SceneLayerStack &stack, input::InputContext &input,
                    asset::AssetScope &assets)
      : stack(stack), input(input), assets(assets) {}

  SceneLayerStack &getStack() const { return this->stack; }

  input::InputContext &getInput() const { return this->input; }

  asset::AssetScope &getAssets() const { return this->assets; }
};

} // namespace aengine::scene
