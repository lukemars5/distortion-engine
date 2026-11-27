#include "Renderer.h"

#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"

void Renderer::Initialise(const int width, const int height)
{
	glViewport(0, 0, width, height);

	std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
	std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	if (!m_cubeShader.Initialise("shaders/vertex.glsl", "shaders/frag.glsl"))
	{
		std::cerr << "Failed to initialise Shader class" << std::endl;
		return;
	}

	if (!m_lightShader.Initialise("shaders/vertex.glsl", "shaders/lightFrag.glsl"))
	{
		std::cerr << "Failed to initialise light Shader class" << std::endl;
		return;
	}

	glGenVertexArrays(1, &m_VAO);

	unsigned int VBO{};
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(float), m_vertices.data(), GL_STATIC_DRAW);

	glBindVertexArray(m_VAO);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glGenVertexArrays(1, &m_lightVAO);
	glBindVertexArray(m_lightVAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	m_diffuseMap = LoadTexture("assets/textures/container_d.png");
	m_specularMap = LoadTexture("assets/textures/container_s.png");

	m_cubeShader.Use();
	m_cubeShader.SetInt("material.diffuse", 0);
	m_cubeShader.SetInt("material.specular", 1);
	// m_cubeShader.SetFloat("pointLights[0].constant", 1.0f);
}

void Renderer::Clear()
{
	glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render(const Camera& camera, const float aspectRatio)
{
	if (!m_VAO) return;

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_diffuseMap);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, m_specularMap);

	m_cubeShader.Use();
	m_cubeShader.SetVector3("directionalLight.direction", Vector3(-0.2f, -1.0f, -0.3f));
	m_cubeShader.SetVector3("directionalLight.ambient", Vector3(0.05f));
	m_cubeShader.SetVector3("directionalLight.diffuse", Vector3(0.4f));
	m_cubeShader.SetVector3("directionalLight.specular", Vector3(0.5f));

	m_cubeShader.SetFloat("material.shininess", 32.0f);
	m_cubeShader.SetVector3("viewPosition", camera.GetPosition());

	m_cubeShader.SetMatrix4("projection", camera.GetProjectionMatrix(aspectRatio));
	m_cubeShader.SetMatrix4("view", camera.GetViewMatrix());

	glBindVertexArray(m_VAO);

	for (int i = 0; i < m_cubePositions.size(); ++i)
	{
		Matrix4 modelMatrix{ Matrix4(1.0f) };
		modelMatrix = glm::translate(modelMatrix, m_cubePositions[i]);
		const float angle = 20.0f * i;
		modelMatrix = glm::rotate(modelMatrix, (float)glfwGetTime() * (glm::radians(angle) + 1), Vector3(1.0f, 0.3f, 0.5f));
		m_cubeShader.SetMatrix4("model", modelMatrix);

		glDrawArrays(GL_TRIANGLES, 0, 36);
	}
}

unsigned int Renderer::LoadTexture(const std::string& path)
{
	unsigned int id;
	glGenTextures(1, &id);

	int width;
	int height;
	int components;

	if (unsigned char* data{ stbi_load(path.c_str(), &width, &height, &components, 0) })
	{
		GLenum format;
		if (components == 1)
		{
			format = GL_RED;
		}
		else if (components == 3)
		{
			format = GL_RGB;
		}
		else if (components == 4)
		{
			format = GL_RGBA;
		}
		else
		{
			std::cerr << "Invalid number of components on " << path << std::endl;
			std::cout << "Texture failed to load at path: " << path << std::endl;
			return id;
		}

		glBindTexture(GL_TEXTURE_2D, id);
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}
	else
	{
		std::cout << "Texture failed to load at path: " << path << std::endl;
		stbi_image_free(data);
	}

	return id;
}
