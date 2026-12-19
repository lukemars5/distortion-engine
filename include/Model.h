#pragma once

#include "Mesh.h"

class Model
{
public:
	explicit Model(const MeshData& data);

private:
	Mesh m_mesh;
};