#pragma once

#include <string>

#include <assimp/scene.h>

#include "Mesh.h"
#include "Shader.h"

class Model
{
public:
	explicit Model(const std::string& path);

	void Draw(const Shader& shader) const;

private:
	static unsigned int LoadTextureFromFile(const std::string& path, const std::string& directory);

	void LoadModel(const std::string& path);
	void ProcessNode(aiNode* node, const aiScene* scene);
	Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
	std::vector<Texture> LoadMaterialTextures(const aiMaterial* material, aiTextureType textureType, const std::string& name);

	std::vector<Mesh> m_meshes;
	std::vector<Texture> m_loadedTextures;
	std::string m_directory;
};
