#include "Model.h"

#include <iostream>

// External
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <assimp/Importer.hpp>
#include <glad/gl.h>

Model::Model(const ModelAsset& asset)
{
	m_rootNode = asset.rootNode;

	for (const MeshData& meshData : asset.meshes)
	{
		m_meshes.emplace_back(meshData, std::vector<TextureReference>{});
	}
}

void Model::Draw(const Shader& shader, const Matrix4& transform) const
{
	DrawNode(m_rootNode, transform, shader);
}

void Model::DrawNode(const ModelNode& node, const Matrix4& parentTransform, const Shader& shader) const
{
	const Matrix4 nodeTransform{ parentTransform * node.localTransform };
	shader.SetMatrix4("model", nodeTransform);

	for (const unsigned int meshIndex : node.meshIndices)
	{
		if (meshIndex < m_meshes.size())
		{
			m_meshes[meshIndex].Draw(shader);
		}
	}

	for (const ModelNode& child : node.children)
	{
		DrawNode(child, nodeTransform, shader);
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

std::vector<TextureReference> Model::LoadMaterialTextures(const aiMaterial* material, const aiTextureType textureType, const std::string& name)
{
	std::vector<TextureReference> textures;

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
			TextureReference texture;
			texture.id = LoadTextureFromFile(string.C_Str(), m_directory);
			texture.name = name;
			texture.path = string.C_Str();
			textures.emplace_back(texture);
			m_loadedTextures.emplace_back(texture);
		}
	}

	return textures;
}
