#pragma once

#include "Distortion/Core/Camera.h"
#include "Distortion/Rendering/MeshRenderer.h"
#include "Distortion/Rendering/Model.h"
#include "Distortion/Rendering/Shader.h"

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
