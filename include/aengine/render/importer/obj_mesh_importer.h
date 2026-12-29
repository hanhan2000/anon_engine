#pragma once

#include "aengine/asset/asset_importer.h"
#include "aengine/render/mesh.h"

#include <string>
#include <vector>

namespace aengine::render {

class ObjMeshImporter final : public asset::TypedAssetImporter<Mesh> {
private:
  RenderResourceApi &resources;

public:
  explicit ObjMeshImporter(RenderResourceApi &resources)
      : resources(resources) {}

  std::vector<std::string> getExtensions() const override;

protected:
  bool import(asset::AssetManager &assetManager, const std::string &path,
              Mesh &mesh) const override;
};

} // namespace aengine::render
