#include "ModelLoader.h"

#include <iostream>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

#include "Mesh.h"
#include "Model.h"

ModelLoader& ModelLoader::GetInstance()
{
	static ModelLoader instance;
	return instance;
}

ModelLoader::ModelLoader() {}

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
			aiFace face{ mesh->mFaces[j] };
			for (int k = 0; k < face.mNumIndices; ++k)
			{
				meshData.indices.emplace_back(face.mIndices[k]);
			}
		}
	}

	return meshData;
}

Model ModelLoader::CreateModel(const std::string& path)
{
	return Model(LoadMesh(path));
}
