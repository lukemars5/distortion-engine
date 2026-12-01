#include "Distortion/Rendering/Shader.h"

#include <fstream>
#include <iostream>
#include <sstream>

#include <glad/gl.h>

Shader::~Shader()
{
	if (!m_id) return;

	glDeleteProgram(m_id);
}

bool Shader::Initialise(const std::string& vertexPath, const std::string& fragmentPath)
{
	const unsigned int vertexShader{ glCreateShader(GL_VERTEX_SHADER) };
	const char* vertexShaderSource{ LoadShader(vertexPath) };
	glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);

	if (!CompileShader(vertexShader))
	{
		glDeleteShader(vertexShader);
		return false;
	}

	const unsigned int fragmentShader{ glCreateShader(GL_FRAGMENT_SHADER) };
	const char* fragmentShaderSource{ LoadShader(fragmentPath) };
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);

	if (!CompileShader(fragmentShader))
	{
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
		return false;
	}

	LinkProgram(vertexShader, fragmentShader);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	return true;
}

void Shader::Use()
{
	glUseProgram(m_id);
}

void Shader::SetBool(const std::string& name, const bool value) const
{
	glUniform1i(GetUniformLocation(name), static_cast<int>(value));
}

void Shader::SetInt(const std::string& name, const int value) const
{
	glUniform1i(GetUniformLocation(name), value);
}

void Shader::SetFloat(const std::string& name, const float value) const
{
	glUniform1f(GetUniformLocation(name), value);
}

void Shader::SetVector3(const std::string& name, const Vector3& value) const
{
	glUniform3f(GetUniformLocation(name), value.x, value.y, value.z);
}

void Shader::SetMatrix4(const std::string& name, const Matrix4& value) const
{
	glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &value[0][0]);
}

const char* Shader::LoadShader(const std::string& path)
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

bool Shader::CompileShader(const unsigned int shader)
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

void Shader::LinkProgram(const unsigned int vertexShader, const unsigned int fragmentShader)
{
	m_id = glCreateProgram();
	glAttachShader(m_id, vertexShader);
	glAttachShader(m_id, fragmentShader);
	glLinkProgram(m_id);

	int success{};
	glGetProgramiv(m_id, GL_LINK_STATUS, &success);

	if (!success)
	{
		char infoLog[512];
		glGetProgramInfoLog(m_id, 512, nullptr, infoLog);
		std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;

		glDeleteProgram(m_id);
		m_id = 0;
	}
}

int Shader::GetUniformLocation(const std::string& name) const
{
	if (m_uniformLocations.contains(name))
	{
		return m_uniformLocations.at(name);
	}

	const int location{ glGetUniformLocation(m_id, name.c_str()) };

	m_uniformLocations.emplace(name, location);
	return location;
}
