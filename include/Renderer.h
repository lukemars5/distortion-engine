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

	std::array<float, 12> m_vertices[12]{ {
		 0.5f,  0.5f, 0.0f,
		 0.5f, -0.5f, 0.0f,
		-0.5f, -0.5f, 0.0f,
		-0.5f,  0.5f, 0.0f,
	} };

	std::array<unsigned int, 6> m_indices{ {
			0, 1, 3,
			1, 2, 3,
	} };

	const char* m_vertexShaderSource{
		"#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"out vec4 vertexColor;\n"
		"void main()\n"
		"{\n"
		"   gl_Position = vec4(aPos, 1.0);\n"
		"   vertexColor = vec4(0.5, 0.0, 0.0, 1.0);\n"
		"}\0"
	};

	const char* m_fragmentShaderSource{
		"#version 330 core\n"
		"out vec4 FragColor;\n"
		"uniform vec4 ourColor;\n"
		"void main()\n"
		"{\n"
		"   FragColor = ourColor;\n"
		"}\n\0"
	};

	unsigned int m_shaderProgram{};
	unsigned int m_VBO{};
	unsigned int m_VAO{};
	unsigned int m_EBO{};
};
