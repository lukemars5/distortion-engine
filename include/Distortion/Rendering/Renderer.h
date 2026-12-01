#pragma once

#include "Camera.h"
#include "MeshRenderer.h"
#include "Model.h"
#include "Shader.h"

class Renderer
{
public:
	static void Clear();

	void Initialise(int width, int height);
	void BeginScene(const Camera& camera, float aspectRatio);

	void DrawModel(const Model& model, const Matrix4& transform) const;

private:
	Shader m_shader{};
};
