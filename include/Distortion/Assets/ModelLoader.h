#pragma once

#include <filesystem>

#include <assimp/scene.h>

#include "Distortion/Assets/ModelAsset.h"

class ModelLoader
{
public:
	ModelAsset Load(const std::string& path);

private:
	void LoadMaterialTextures(ModelAsset& model);
	MaterialAsset ProcessMaterial(const aiMaterial* material, const std::filesystem::path& modelDirectory);

	ModelNode ProcessNode(const aiNode* node);
	MeshData ProcessMesh(const aiMesh* mesh);
};
