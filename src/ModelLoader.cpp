#include "ModelLoader.h"

#include <iostream>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

ModelAsset ModelLoader::Load(const std::string& path)
{
	Assimp::Importer importer;

	const aiScene* scene{ importer.ReadFile(
		path,
		aiProcess_Triangulate |
		aiProcess_FlipUVs |
		aiProcess_GenSmoothNormals |
		aiProcess_CalcTangentSpace |
		aiProcess_JoinIdenticalVertices
		) };

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		throw std::runtime_error("ERROR::ASSIMP::" + std::string(importer.GetErrorString()));
	}

	ModelAsset model;

	model.meshes.reserve(scene->mNumMeshes);

	for (unsigned int i = 0; i < scene->mNumMeshes; ++i)
	{
		model.meshes.emplace_back(ProcessMesh(scene->mMeshes[i]));
	}

	model.rootNode = ProcessNode(scene->mRootNode);
}

MeshData ModelLoader::ProcessMesh(const aiMesh* mesh)
{
	MeshData meshData;

	meshData.vertices.reserve(mesh->mNumVertices);

	for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
	{
		Vertex vertex{};

		vertex.position = Vector3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);

		if (mesh->HasNormals())
		{
			vertex.normal = Vector3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
		}

		if (mesh->HasTextureCoords(0))
		{
			vertex.uv = Vector2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
		}

		if (mesh->HasTangentsAndBitangents())
		{
			vertex.tangent = Vector3(mesh->mTangents[i].x, mesh->mTangents[i].y, mesh->mTangents[i].z);
			vertex.bitangent = Vector3(mesh->mBitangents[i].x, mesh->mBitangents[i].y, mesh->mBitangents[i].z);
		}

		meshData.vertices.emplace_back(vertex);
	}

	for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
	{
		const aiFace& face{ mesh->mFaces[i] };

		for (int j = 0; j < face.mNumIndices; ++j)
		{
			meshData.indices.emplace_back(face.mIndices[j]);
		}
	}

	meshData.materialIndex = mesh->mMaterialIndex;

	return meshData;
}
