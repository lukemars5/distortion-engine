#pragma once

#include "Mesh.h"
#include "Model.h"

class ModelLoader
{
public:
	ModelLoader(ModelLoader const&) = delete;
	void operator=(ModelLoader const&) = delete;

	static ModelLoader& GetInstance();

private:
	ModelLoader();

	MeshData LoadMesh(const std::string& path);
	Model CreateModel(const std::string& path);
};
