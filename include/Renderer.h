#pragma once

#include "Camera.h"
#include "Model.h"
#include "Shader.h"

class Renderer
{
public:
	~Renderer();

	void Initialise(int width, int height);

	static void Clear();
	void Render(const Camera& camera, float aspectRatio);

private:
	Shader m_shader{};
	Model* m_model{ nullptr };
};
