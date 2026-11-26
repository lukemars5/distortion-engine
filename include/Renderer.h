#pragma once
#include <array>

class Renderer
{
public:
	// ~Renderer();

	void Initialise(int width, int height);
	static void Clear();
	void Render() const;

private:
	static bool CompileShader(unsigned int shader);
	bool LinkProgram(unsigned int vertexShader, unsigned int fragmentShader);

	std::array<float, 9> m_vertices[9]{ {
		-0.5f, -0.5f, 0.0f,
		 0.5f, -0.5f, 0.0f,
		 0.0f,  0.5f, 0.0f,
	} };

	const char* m_vertexShaderSource{
		"#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"void main()\n"
		"{\n"
		"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
		"}\0"
	};

	const char* m_fragmentShaderSource{
		"#version 330 core\n"
		"out vec4 FragColor;\n"
		"void main()\n"
		"{\n"
		"   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
		"}\n\0"
	};

	unsigned int m_shaderProgram{};
	unsigned int m_VBO{};
	unsigned int m_VAO{};
};
