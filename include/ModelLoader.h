#pragma once

#include "Mesh.h"
#include "Model.h"

struct ModelConfig
{
	std::string id;
	std::string path;
};

class ModelLoader
{
public:
	ModelLoader(ModelLoader const&) = delete;
	void operator=(ModelLoader const&) = delete;

	static ModelLoader& GetInstance();

	Model* GetModel(const std::string& modelName);

private:
	ModelLoader();

	void LoadModels(const std::vector<ModelConfig>& manifest);

	static std::vector<ModelConfig> LoadManifest(const std::string& path);
	static Model CreateModel(const std::string& path);
	static MeshData LoadMesh(const std::string& path);

	std::unordered_map<std::string, Model> m_models;
};
