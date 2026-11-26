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
	std::array<float, 36> m_vertices = {
		 0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
		 0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
		-0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
		-0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f,
   };

	std::array<unsigned int, 6> m_indices = {
		0, 1, 3,
		1, 2, 3,
	};

	Shader m_shader{};
	unsigned int m_VAO{};
	unsigned int m_texture_1{};
	unsigned int m_texture_2{};
};
