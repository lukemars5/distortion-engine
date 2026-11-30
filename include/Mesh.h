#pragma once

#include <string>
#include <vector>

#include "ModelAsset.h"
#include "Shader.h"

struct Texture
{
	unsigned int id;
	std::string name;
	std::string path;
};

class Mesh
{
public:
	Mesh() = delete;
	Mesh(const Mesh&) = delete;
	Mesh(Mesh&& other) noexcept;
	Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, const std::vector<Texture>& textures);
	Mesh(const MeshData& meshData, const std::vector<Texture>& textures);

	Mesh& operator=(const Mesh&) = delete;
	
	~Mesh();

	void Draw(const Shader& shader) const;

private:
	void SetupMesh();

	std::vector<Vertex> m_vertices;
	std::vector<unsigned int> m_indices;
	std::vector<Texture> m_textures;

	unsigned int m_VAO;
	unsigned int m_VBO;
	unsigned int m_EBO;
};
