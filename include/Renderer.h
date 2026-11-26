#pragma once
#include <array>
#include <string>

class Renderer
{
public:
	// ~Renderer();

	void Initialise(int width, int height);
	static void Clear();
	void Render() const;

private:
	static const char* LoadShader(const std::string& path);
	static bool CompileShader(unsigned int shader);
	bool LinkProgram(unsigned int vertexShader, unsigned int fragmentShader);

	std::array<float, 18> m_vertices = {
		0.5f, -0.5f, 0.0f,  1.0f, 0.0f, 0.0f,
	   -0.5f, -0.5f, 0.0f,  0.0f, 1.0f, 0.0f,
		0.0f,  0.5f, 0.0f,  0.0f, 0.0f, 1.0f,
   };

	std::array<unsigned int, 6> m_indices{ {
			0, 1, 3,
			1, 2, 3,
	} };

	unsigned int m_shaderProgram{};
	unsigned int m_VBO{};
	unsigned int m_VAO{};
	unsigned int m_EBO{};
};
