#include "Model.h"

Model::Model(const MeshData& data) : m_mesh(data) {}

void Model::Draw() const
{
	m_mesh.Draw();
}
