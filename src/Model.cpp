#include "Model.h"

Model::Model(const ModelAsset& asset)
{
	m_rootNode = asset.rootNode;

	m_textures.reserve(asset.textures.size());

	for (const TextureAsset& textureAsset : asset.textures)
	{
		m_textures.emplace_back(textureAsset);
	}

	for (const MeshData& meshData : asset.meshes)
	{
		std::vector<TextureReference> textures;

		const MaterialAsset& material{ asset.materials.at(meshData.materialIndex) };

		for (const MaterialTextureReference& textureReference : material.textures)
		{
			const Texture& texture{ m_textures.at(textureReference.textureIndex) };
			textures.push_back({texture.GetID(), textureReference.name, textureReference.path});
		}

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
