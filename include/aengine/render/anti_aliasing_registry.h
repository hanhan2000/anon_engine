#pragma once

#include "aengine/render/anti_aliasing_method.h"

#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace aengine::render {

struct AntiAliasingMethodEntry {
  AntiAliasingMethodDesc desc;
  AntiAliasingMethodFactory factory;
};

// 渲染线程持有的抗锯齿方法表。内置方法与开发者方法使用同一套注册路径。
class AntiAliasingRegistry {
private:
  std::unordered_map<std::string, AntiAliasingMethodEntry> methods;

public:
  AntiAliasingRegistry() = default;
  ~AntiAliasingRegistry() = default;

  AntiAliasingRegistry(const AntiAliasingRegistry &) = delete;
  AntiAliasingRegistry &operator=(const AntiAliasingRegistry &) = delete;

  // 注册一个方法；名字为空、工厂为空或名字重复时返回 false。
  bool add(std::string name, AntiAliasingMethodDesc desc,
           AntiAliasingMethodFactory factory);
  // 按名字查询方法与元信息；不存在时返回 nullptr。
  const AntiAliasingMethodEntry *find(std::string_view name) const;
  bool contains(std::string_view name) const;

  // 用注册的工厂创建一个尚未初始化 GPU 资源的方法实例。
  std::unique_ptr<AntiAliasingMethod> create(std::string_view name) const;
  // 返回按名字排序的已注册方法名，供设置或调试界面使用。
  std::vector<std::string> getNames() const;

  void clear();
};

} // namespace aengine::render
