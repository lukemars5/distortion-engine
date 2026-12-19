#include "ModelLoader.h"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <nlohmann/json.hpp>

#include "Constants.h"
#include "Mesh.h"
#include "Model.h"
#include "Utilities.h"

ModelLoader& ModelLoader::GetInstance()
{
	static ModelLoader instance;
	return instance;
}

Model* ModelLoader::GetModel(const std::string& modelName)
{
	const auto it{ m_models.find(modelName) };

	if (it == m_models.end())
	{
		std::cerr << "Error: Couldn't find model \"" << modelName << "\"\n";
		return nullptr;
	}

	return &it->second;
}

ModelLoader::ModelLoader()
{
	// LoadModels(kModelsPath);
	LoadManifest(kModelManifestPath);
}

void ModelLoader::LoadModels(const std::string& path)
{
	for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(path))
	{
		if (entry.path().extension() == ".fbx" || entry.path().extension() == ".obj")
		{
			m_models.emplace(entry.path().stem().string(), CreateModel(entry.path().string()));
		}
	}
}

MeshData ModelLoader::LoadMesh(const std::string& path)
{
	Assimp::Importer importer;
	const aiScene* scene{ importer.ReadFile(path, aiPostProcessSteps::aiProcess_Triangulate | aiPostProcessSteps::aiProcess_FlipUVs) };

	MeshData meshData{};

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cerr << "Assimp Error: " << importer.GetErrorString() << std::endl;
		return meshData;
	}

	for (unsigned int i = 0; i < scene->mNumMeshes; ++i)
	{
		const aiMesh* mesh{ scene->mMeshes[i] };

		for (unsigned int j = 0; j < mesh->mNumVertices; ++j)
		{
			Vertex vertex;
			vertex.position = Vector3(mesh->mVertices[j].x, mesh->mVertices[j].y, mesh->mVertices[j].z);

			if (mesh->HasNormals())
			{
				vertex.normal = Vector3(mesh->mNormals[j].x, mesh->mNormals[j].y, mesh->mNormals[j].z);
			}

			if (mesh->HasTextureCoords(0))
			{
				vertex.uv = Vector2(mesh->mTextureCoords[0][j].x, mesh->mTextureCoords[0][j].y);

				if (mesh->HasTangentsAndBitangents())
				{
					vertex.tangent = Vector3(mesh->mTangents[j].x, mesh->mTangents[j].y, mesh->mTangents[j].z);
					vertex.bitangent = Vector3(mesh->mBitangents[j].x, mesh->mBitangents[j].y, mesh->mBitangents[j].z);
				}
			}

			meshData.vertices.emplace_back(vertex);
		}

		for (unsigned int j = 0; j < mesh->mNumFaces; ++j)
		{
			const aiFace& face{ mesh->mFaces[j] };
			for (int k = 0; k < face.mNumIndices; ++k)
			{
				meshData.indices.emplace_back(static_cast<unsigned int>(meshData.vertices.size()) + face.mIndices[k]);
			}
		}
	}

	return meshData;
}

std::vector<ModelConfig> ModelLoader::LoadManifest(const std::string& path)
{
	std::ifstream file(kModelManifestPath);
	assert(file);

	nlohmann::json data = nlohmann::json::parse(file);
	assert(!data.is_null() && data.contains("models"));

	return data["models"].get<std::vector<ModelConfig>>();
}

Model ModelLoader::CreateModel(const std::string& path)
{
	return Model(LoadMesh(path));
}
