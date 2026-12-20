#include "ModelLoader.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <nlohmann/json.hpp>

#include "Constants.h"
#include "Mesh.h"
#include "Model.h"
// ReSharper disable once CppUnusedIncludeDirective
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
	LoadModels(LoadManifest(kModelManifestPath));
}

void ModelLoader::LoadModels(const std::vector<ModelConfig>& manifest)
{
	for (const ModelConfig& config : manifest)
	{
		if (m_models.contains(config.id))
		{
			std::cerr << "Warning: Duplicate model ID \"" << config.id << "\"\n";
			continue;
		}

		m_models.emplace(config.id, CreateModel(config.path));
	}
}

MeshData ModelLoader::LoadMesh(const std::string& path)
{
	Assimp::Importer importer;
	const aiScene* scene{ importer.ReadFile(path, aiPostProcessSteps::aiProcess_Triangulate | aiPostProcessSteps::aiProcess_FlipUVs) };

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cerr << "Assimp Error: " << importer.GetErrorString() << std::endl;
		return{};
	}

	MeshData meshData{};

	for (unsigned int i = 0; i < scene->mNumMeshes; ++i)
	{
		const unsigned int baseVertex = static_cast<unsigned int>(meshData.vertices.size());
		const aiMesh* mesh{ scene->mMeshes[i] };

		for (unsigned int j = 0; j < mesh->mNumVertices; ++j)
		{
			Vertex vertex{};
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
				meshData.indices.emplace_back(baseVertex + face.mIndices[k]);
			}
		}
	}

	return meshData;
}

std::vector<ModelConfig> ModelLoader::LoadManifest(const std::string& path)
{
	std::ifstream file(path);
	if (!file.is_open() || !file)
	{
		throw std::runtime_error("Error: Failed to open model manifest: " + path);
	}

	nlohmann::json data = nlohmann::json::parse(file);
	if (!data.contains("models") || !data["models"].is_array())
	{
		throw std::runtime_error("Error: Invalid model manifest");
	}

	return data["models"].get<std::vector<ModelConfig>>();
}

Model ModelLoader::CreateModel(const std::string& path)
{
	return Model(LoadMesh(path));
}
