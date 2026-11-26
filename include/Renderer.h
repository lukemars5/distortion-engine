#pragma once

#include <array>

#include "Shader.h"

class Renderer
{
public:
	void Initialise(int width, int height);
	static void Clear();
	void Render();

private:
	std::array<float, 18> m_vertices = {
		0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
	   -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
		0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f,
   };

	Shader m_shader{};
	unsigned int m_VBO{};
	unsigned int m_VAO{};
	unsigned int m_EBO{};
};
