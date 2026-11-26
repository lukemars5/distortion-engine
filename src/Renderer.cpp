#include "Renderer.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

void Renderer::Initialise(const int width, const int height)
{
	glViewport(0, 0, width, height);

	std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
	std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	unsigned int vertexShader{ glCreateShader(GL_VERTEX_SHADER) };
	const char* vertexShaderSource{ LoadShader("shaders/vertex.glsl") };
	glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);

	if (!CompileShader(vertexShader))
	{
		glDeleteShader(vertexShader);
		return;
	}

	unsigned int fragmentShader{ glCreateShader(GL_FRAGMENT_SHADER) };
	const char* fragmentShaderSource{ LoadShader("shaders/frag.glsl") };
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);

	if (!CompileShader(fragmentShader))
	{
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
		return;
	}

	const bool isProgramLinked{ LinkProgram(vertexShader, fragmentShader) };

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	if (!isProgramLinked) return;

	glGenVertexArrays(1, &m_VAO);
	glBindVertexArray(m_VAO);

	glGenBuffers(1, &m_VBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(m_vertices), m_vertices, GL_STATIC_DRAW);

	glGenBuffers(1, &m_EBO);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(m_indices), m_indices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

void Renderer::Clear()
{
	glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render() const
{
	if (!m_shaderProgram || !m_VAO) return;

	glUseProgram(m_shaderProgram);

	float time{ (float)glfwGetTime() };
	float greenValue{ sin(time) / 2.0f + 0.5f };
	int vertexColorLocation{ glGetUniformLocation(m_shaderProgram, "ourColor") };
	glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);

	glBindVertexArray(m_VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
}

const char* Renderer::LoadShader(const std::string& path)
{
	static std::string shaderSource;
	const std::ifstream file(path);

	if (!file.is_open())
	{
		std::cerr << "Failed to open shader: " << path << std::endl;
		return "";
	}

	std::stringstream buffer;
	buffer << file.rdbuf();

	shaderSource = buffer.str();

	return shaderSource.c_str();
}

bool Renderer::CompileShader(const unsigned int shader)
{
	glCompileShader(shader);

	int success{};
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		char infoLog[512];
		glGetShaderInfoLog(shader, 512, nullptr, infoLog);
		std::cerr << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;

		return false;
	}

	return true;
}

bool Renderer::LinkProgram(const unsigned int vertexShader, const unsigned int fragmentShader)
{
	m_shaderProgram = glCreateProgram();
	glAttachShader(m_shaderProgram, vertexShader);
	glAttachShader(m_shaderProgram, fragmentShader);
	glLinkProgram(m_shaderProgram);

	int success{};
	glGetProgramiv(m_shaderProgram, GL_LINK_STATUS, &success);

	if (!success)
	{
		char infoLog[512];
		glGetProgramInfoLog(m_shaderProgram, 512, nullptr, infoLog);
		std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;

		glDeleteProgram(m_shaderProgram);
		m_shaderProgram = 0;

		return false;
	}

	return true;
}
