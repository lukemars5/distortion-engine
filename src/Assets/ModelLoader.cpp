#include "Distortion/Assets/ModelLoader.h"

#include <filesystem>

#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>

#include "Distortion/Assets/TextureLoader.h"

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

	const std::filesystem::path modelDirectory = std::filesystem::path(path).parent_path();

	ModelAsset model;

	model.meshes.reserve(scene->mNumMeshes);

	for (unsigned int i = 0; i < scene->mNumMeshes; ++i)
	{
		model.meshes.emplace_back(ProcessMesh(scene->mMeshes[i]));
	}

	model.materials.reserve(scene->mNumMaterials);

	for (unsigned int i = 0; i < scene->mNumMaterials; ++i)
	{
		model.materials.emplace_back(ProcessMaterial(scene->mMaterials[i], modelDirectory));
	}

	for (const MeshData& mesh : model.meshes)
	{
		if (mesh.materialIndex >= model.materials.size())
		{
			throw std::runtime_error("Mesh references an invalid material index");
		}
	}

	LoadMaterialTextures(model);

	model.rootNode = ProcessNode(scene->mRootNode);

	return model;
}

void ModelLoader::LoadMaterialTextures(ModelAsset& model)
{
	for (MaterialAsset& material : model.materials)
	{
		for (MaterialTextureReference& reference : material.textures)
		{
			const auto existing = std::ranges::find_if(model.textures,
				[&](const TextureAsset& texture)
				{
					return texture.path == reference.path;
				});

			if (existing != model.textures.end())
			{
				reference.textureIndex = static_cast<unsigned int>(std::distance(model.textures.begin(), existing));
			}
			else
			{
				reference.textureIndex = static_cast<unsigned int>(model.textures.size());
				model.textures.emplace_back(TextureLoader::Load(reference.path));
			}

			if (reference.textureIndex >= model.textures.size())
			{
				throw std::runtime_error("Material references an invalid texture index: " + reference.path);
			}
		}
	}
}

MaterialAsset ModelLoader::ProcessMaterial(const aiMaterial* material, const std::filesystem::path& modelDirectory)
{
	MaterialAsset materialAsset;

	aiString name;
	material->Get(AI_MATKEY_NAME, name);

	materialAsset.name = name.C_Str();

	auto loadTextures = [&](const aiTextureType type, const std::string& textureName)
	{
		for (unsigned int i = 0; i < material->GetTextureCount(type); ++i)
		{
			aiString texturePath;
			material->GetTexture(type, i, &texturePath);

			MaterialTextureReference textureReference;
			textureReference.name = textureName;

			std::filesystem::path resolvedPath(texturePath.C_Str());

			if (resolvedPath.is_relative())
			{
				resolvedPath = modelDirectory / resolvedPath;
			}

			textureReference.path = resolvedPath.lexically_normal().string();

			materialAsset.textures.emplace_back(textureReference);
		}
	};

	loadTextures(aiTextureType_DIFFUSE, "diffuse");
	loadTextures(aiTextureType_SPECULAR, "specular");
	loadTextures(aiTextureType_NORMALS, "normal");

	return materialAsset;
}

ModelNode ModelLoader::ProcessNode(const aiNode* node)
{
	ModelNode modelNode;

	modelNode.name = node->mName.C_Str();

	const aiMatrix4x4& transform{ node->mTransformation };

	modelNode.localTransform[0][0] = transform.a1;
	modelNode.localTransform[1][0] = transform.a2;
	modelNode.localTransform[2][0] = transform.a3;
	modelNode.localTransform[3][0] = transform.a4;

	modelNode.localTransform[0][1] = transform.b1;
	modelNode.localTransform[1][1] = transform.b2;
	modelNode.localTransform[2][1] = transform.b3;
	modelNode.localTransform[3][1] = transform.b4;

	modelNode.localTransform[0][2] = transform.c1;
	modelNode.localTransform[1][2] = transform.c2;
	modelNode.localTransform[2][2] = transform.c3;
	modelNode.localTransform[3][2] = transform.c4;

	modelNode.localTransform[0][3] = transform.d1;
	modelNode.localTransform[1][3] = transform.d2;
	modelNode.localTransform[2][3] = transform.d3;
	modelNode.localTransform[3][3] = transform.d4;

	for (unsigned int i = 0; i < node->mNumMeshes; ++i)
	{
		modelNode.meshIndices.emplace_back(node->mMeshes[i]);
	}

	for (unsigned int i = 0; i < node->mNumChildren; ++i)
	{
		modelNode.children.emplace_back(ProcessNode(node->mChildren[i]));
	}

	return modelNode;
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
