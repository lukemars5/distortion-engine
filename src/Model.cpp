#include "Model.h"

#include <iostream>

// External
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <glad/gl.h>


Model::Model(const std::string& path)
{
	LoadModel(path);
}

void Model::Draw(const Shader& shader) const
{
	for (int i = 0; i < m_meshes.size(); ++i)
	{
		m_meshes[i].Draw(shader);
	}
}

unsigned int Model::LoadTextureFromFile(const std::string& path, const std::string& directory)
{
	std::string filename{std::string(path)};
	filename = directory + "/" + filename;

	unsigned int id;
	glGenTextures(1, &id);

	int width;
	int height;
	int components;

	if (unsigned char* data{ stbi_load(filename.c_str(), &width, &height, &components, 0) })
	{
		GLenum format;
		if (components == 1)
		{
			format = GL_RED;
		}
		else if (components == 3)
		{
			format = GL_RGB;
		}
		else if (components == 4)
		{
			format = GL_RGBA;
		}
		else
		{
			std::cerr << "Invalid number of components on " << path << std::endl;
			std::cout << "Texture failed to load at path: " << path << std::endl;
			return id;
		}

		glBindTexture(GL_TEXTURE_2D, id);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}
	else
	{
		std::cout << "Texture failed to load at path: " << path << std::endl;
		stbi_image_free(data);
	}

	return id;
}

void Model::LoadModel(const std::string& path)
{
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(path, aiPostProcessSteps::aiProcess_Triangulate | aiPostProcessSteps::aiProcess_FlipUVs);

	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cerr << "ERROR::ASSIMP::" << importer.GetErrorString() << std::endl;
		return;
	}

	m_directory = path.substr(0, path.find_last_of("/"));

	ProcessNode(scene->mRootNode, scene);
}

void Model::ProcessNode(aiNode* node, const aiScene* scene)
{
	for (unsigned int i = 0; i < node->mNumMeshes; ++i)
	{
		aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
		m_meshes.emplace_back(ProcessMesh(mesh, scene));
	}

	for (unsigned int i = 0; i < node->mNumChildren; ++i)
	{
		ProcessNode(node->mChildren[i], scene);
	}
}

Mesh Model::ProcessMesh(aiMesh* mesh, const aiScene* scene)
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
	std::vector<Texture> textures;

	for (unsigned int i = 0; i < mesh->mNumVertices; ++i)
	{
		Vertex vertex;

		Vector3 vector{ Vector3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z) };
		vertex.position = vector;

		if (mesh->HasNormals())
		{
			vector = Vector3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
			vertex.normal = vector;
		}

		if (mesh->HasTextureCoords(0))
		{
			Vector2 uv{ Vector2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y) };
			vertex.uv = uv;

			if (mesh->HasTangentsAndBitangents())
			{
				vector = Vector3(mesh->mTangents[i].x, mesh->mTangents[i].y, mesh->mTangents[i].z);
				vertex.tangent = vector;

				vector = Vector3(mesh->mBitangents[i].x, mesh->mBitangents[i].y, mesh->mBitangents[i].z);
				vertex.bitangent = vector;
			}
		}
		else
		{
			vertex.uv = Vector2(0.0f);
		}

		vertices.emplace_back(vertex);
	}

	for (unsigned int i = 0; i < mesh->mNumFaces; ++i)
	{
		aiFace face{ mesh->mFaces[i] };
		for (int j = 0; j < face.mNumIndices; ++j)
		{
			indices.emplace_back(face.mIndices[j]);
		}
	}

	aiMaterial* material{ scene->mMaterials[mesh->mMaterialIndex] };

	std::vector<Texture> diffuseMaps{ LoadMaterialTextures(material, aiTextureType_DIFFUSE, "diffuse") };
	textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());

	std::vector<Texture> specularMaps = LoadMaterialTextures(material, aiTextureType_SPECULAR, "specular");
	textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
	// 3. normal maps
	std::vector<Texture> normalMaps = LoadMaterialTextures(material, aiTextureType_NORMALS, "normal");
	textures.insert(textures.end(), normalMaps.begin(), normalMaps.end());

	return Mesh(vertices, indices, textures);
}

std::vector<Texture> Model::LoadMaterialTextures(const aiMaterial* material, const aiTextureType textureType, const std::string& name)
{
	std::vector<Texture> textures;

	for (unsigned int i = 0; i < material->GetTextureCount(textureType); i++)
	{
		aiString string;
		material->GetTexture(textureType, i, &string);
		bool shouldSkip{};

		for (unsigned int j = 0; j < m_loadedTextures.size(); ++j)
		{
			if (std::strcmp(m_loadedTextures[j].path.data(), string.C_Str()) == 0)
			{
				textures.emplace_back(m_loadedTextures[j]);
				shouldSkip = true;
				break;
			}
		}

		if (!shouldSkip)
		{
			Texture texture;
			texture.id = LoadTextureFromFile(string.C_Str(), m_directory);
			texture.name = name;
			texture.path = string.C_Str();
			textures.emplace_back(texture);
			m_loadedTextures.emplace_back(texture);
		}
	}

	return textures;
}
