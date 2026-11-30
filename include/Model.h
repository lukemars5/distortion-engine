#pragma once

#include <string>

#include <assimp/scene.h>

#include "Mesh.h"
#include "Shader.h"

class Model
{
public:
	explicit Model(const ModelAsset& asset);

	void Draw(const Shader& shader, const Matrix4& transform) const;

private:
	void DrawNode(const ModelNode& node, const Matrix4& parentTransform, const Shader& shader) const;

	static unsigned int LoadTextureFromFile(const std::string& path, const std::string& directory);
	std::vector<TextureReference> LoadMaterialTextures(const aiMaterial* material, aiTextureType textureType, const std::string& name);

	std::vector<Mesh> m_meshes;
	std::vector<TextureReference> m_loadedTextures;
	std::string m_directory;
	ModelNode m_rootNode;
};
