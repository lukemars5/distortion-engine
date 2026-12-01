#pragma once

#include <memory>

#include "Distortion/Rendering/Mesh.h"
#include "Distortion/Rendering/Shader.h"
#include "Distortion/Rendering/Texture.h"

class Model
{
public:
	explicit Model(const ModelAsset& asset);

	void Draw(const Shader& shader, const Matrix4& transform) const;

private:
	void DrawNode(const ModelNode& node, const Matrix4& parentTransform, const Shader& shader) const;

	std::vector<std::unique_ptr<Texture>> m_textures;
	std::vector<Mesh> m_meshes;
	ModelNode m_rootNode;
};
