#include "Model.h"

#include <iostream>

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
