#include "aengine/render/anti_aliasing_registry.h"

#include <algorithm>
#include <utility>

namespace aengine::render {

bool AntiAliasingRegistry::add(std::string name, AntiAliasingMethodDesc desc,
                               AntiAliasingMethodFactory factory) {
  if (name.empty() || !factory)
    return false;
  if (this->methods.contains(name))
    return false;

  this->methods.emplace(
      std::move(name),
      AntiAliasingMethodEntry{desc, std::move(factory)});
  return true;
}

const AntiAliasingMethodEntry *
AntiAliasingRegistry::find(std::string_view name) const {
  const auto found = this->methods.find(std::string(name));
  return found == this->methods.end() ? nullptr : &found->second;
}

bool AntiAliasingRegistry::contains(std::string_view name) const {
  return this->find(name) != nullptr;
}

std::unique_ptr<AntiAliasingMethod>
AntiAliasingRegistry::create(std::string_view name) const {
  const AntiAliasingMethodEntry *entry = this->find(name);
  if (entry == nullptr || !entry->factory)
    return nullptr;

  return entry->factory();
}

std::vector<std::string> AntiAliasingRegistry::getNames() const {
  std::vector<std::string> names;
  names.reserve(this->methods.size());
  for (const auto &entry : this->methods)
    names.push_back(entry.first);
  std::sort(names.begin(), names.end());
  return names;
}

void AntiAliasingRegistry::clear() { this->methods.clear(); }

} // namespace aengine::render
