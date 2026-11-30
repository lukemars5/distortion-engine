#pragma once

#include "Maths.h"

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

struct ModelAsset
{
	std::vector<MeshData> meshes;
};
