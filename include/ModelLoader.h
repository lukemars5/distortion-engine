#pragma once

#include "Mesh.h"
#include "Model.h"

class ModelLoader
{
public:

private:
	MeshData LoadMesh(const std::string& path);
	Model CreateModel(const std::string& path);
};
