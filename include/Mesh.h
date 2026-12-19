#pragma once

#include <string>
#include <vector>

#include "Maths.h"

struct Vertex
{
	Vector3 position;
	Vector3 normal;
	Vector2 uv;
	Vector3 tangent;
	Vector3 bitangent;
};

struct MeshData
{
	std::vector<Vertex> vertices;
	std::vector<unsigned int> indices;
};

struct Texture
{
	unsigned int id;
	std::string name;
	std::string path;
};

class Mesh
{
public:
	explicit Mesh(const MeshData& data);
	Mesh(Mesh&& other) noexcept;

	~Mesh();

	Mesh(const Mesh& other) = delete;

	void Draw() const;

private:
	void SetupBuffers();

	std::vector<Vertex> m_vertices;
	std::vector<unsigned int> m_indices;

	unsigned int m_VAO{};
	unsigned int m_VBO{};
	unsigned int m_EBO{};
};
