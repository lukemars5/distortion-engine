#pragma once
#include <string>

class Shader
{
public:
	~Shader();

	bool Initialise(const std::string& vertexPath, const std::string& fragmentPath);
	void Use();

	void SetBool(const std::string& name, bool value) const;
	void SetInt(const std::string& name, int value) const;
	void SetFloat(const std::string& name, float value) const;

private:
	static const char* LoadShader(const std::string& path);
	static bool CompileShader(unsigned int shader);

	void LinkProgram(unsigned int vertexShader, unsigned int fragmentShader);

	unsigned int m_id{};
};
