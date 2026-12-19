#pragma once

#include "Mesh.h"

class Model
{
public:
	explicit Model(const MeshData& data);

	void Draw() const;
private:
	Mesh m_mesh;
};