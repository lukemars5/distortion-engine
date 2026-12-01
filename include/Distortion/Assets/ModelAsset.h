#pragma once

#include "Distortion/Assets/MaterialAsset.h"
#include "Distortion/Maths/Maths.h"
#include "Distortion/Assets/TextureAsset.h"

struct Vertex
{
	Vector3 position{};
	Vector3 normal{};
	Vector2 uv{};
	Vector3 tangent{};
	Vector3 bitangent{};
};

struct MeshData
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;

	unsigned int materialIndex{};
};

struct ModelNode
{
	std::string name;
	Matrix4 localTransform{ Matrix4(1.0f) };

	std::vector<unsigned int> meshIndices;
	std::vector<ModelNode> children;
};

struct ModelAsset
{
	std::vector<MeshData> meshes;
	std::vector<MaterialAsset> materials;
	std::vector<TextureAsset> textures;

	ModelNode rootNode;
};
