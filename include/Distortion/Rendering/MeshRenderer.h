#pragma once

#include "Component.h"
#include "Model.h"

class Renderer;

class MeshRenderer : public Component
{
public:
	explicit MeshRenderer(Model* model);

	void Render(Renderer&) override;

	Model* GetModel() const;

private:
	Model* m_model{ nullptr };
};
