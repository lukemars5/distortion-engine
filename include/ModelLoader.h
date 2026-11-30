#pragma once

#include <assimp/scene.h>

#include "Mesh.h"
#include "ModelAsset.h"

class ModelLoader
{
public:
	ModelAsset Load(const std::string& path);

private:
	MaterialAsset ProcessMaterial(const aiMaterial* material);

	ModelNode ProcessNode(const aiNode* node);
	MeshData ProcessMesh(const aiMesh* mesh);
};
