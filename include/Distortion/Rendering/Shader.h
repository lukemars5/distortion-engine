#pragma once

#include <string>

#include "Distortion/Maths/Maths.h"

class Shader
{
public:
	~Shader();

	bool Initialise(const std::string& vertexPath, const std::string& fragmentPath);
	void Use();

	void SetBool(const std::string& name, bool value) const;
	void SetInt(const std::string& name, int value) const;
	void SetFloat(const std::string& name, float value) const;
	void SetVector3(const std::string& name, const Vector3& value) const;
	void SetMatrix4(const std::string& name, const Matrix4& value) const;

private:
	static const char* LoadShader(const std::string& path);
	static bool CompileShader(unsigned int shader);

	void LinkProgram(unsigned int vertexShader, unsigned int fragmentShader);

	int GetUniformLocation(const std::string& name) const;

	mutable std::unordered_map<std::string, int> m_uniformLocations;

	unsigned int m_id{};
};
