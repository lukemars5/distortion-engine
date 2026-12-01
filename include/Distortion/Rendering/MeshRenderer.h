#pragma once

#include "Distortion/Scene/Component.h"
#include "Distortion/Rendering/Model.h"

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
