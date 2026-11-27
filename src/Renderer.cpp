#include "Renderer.h"

#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glad/gl.h>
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

	if (!m_shader.Initialise("shaders/vertex.glsl", "shaders/frag.glsl"))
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

	// glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(6 * sizeof(float)));
	// glEnableVertexAttribArray(2);

	glGenVertexArrays(1, &m_lightVAO);
	glBindVertexArray(m_lightVAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// glGenTextures(1, &m_texture_1);
	// glBindTexture(GL_TEXTURE_2D, m_texture_1);
	//
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//
	// int textureWidth;
	// int textureHeight;
	// int channels;
	// stbi_set_flip_vertically_on_load(true);
	//
	// unsigned char* data{ stbi_load("assets/textures/wall.jpg", &textureWidth, &textureHeight, &channels, 0) };
	// if (data)
	// {
	// 	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, textureWidth, textureHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	// 	glGenerateMipmap(GL_TEXTURE_2D);
	// }
	// else
	// {
	// 	std::cout << "Failed to load texture" << std::endl;
	// }
	// stbi_image_free(data);
	//
	// glGenTextures(1, &m_texture_2);
	// glBindTexture(GL_TEXTURE_2D, m_texture_2);
	//
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	// glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//
	// data = stbi_load("assets/textures/awesome_face.png", &textureWidth, &textureHeight, &channels, 0);
	// if (data)
	// {
	// 	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, textureWidth, textureHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	// 	glGenerateMipmap(GL_TEXTURE_2D);
	// }
	// else
	// {
	// 	std::cout << "Failed to load texture" << std::endl;
	// }
	// stbi_image_free(data);
	//
	// m_shader.Use();
	// m_shader.SetInt("texture_1", 0);
	// m_shader.SetInt("texture_2", 1);

	m_shader.Use();
}

void Renderer::Clear()
{
	glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render(const Camera& camera, const float aspectRatio)
{
	if (!m_VAO) return;

	// glActiveTexture(GL_TEXTURE0);
	// glBindTexture(GL_TEXTURE_2D, m_texture_1);
	//
	// glActiveTexture(GL_TEXTURE1);
	// glBindTexture(GL_TEXTURE_2D, m_texture_2);

	constexpr Vector3 lightPosition{ Vector3(1.2f, 1.0f, 2.0f) };

	m_shader.Use();
	m_shader.SetVector3("light.position", lightPosition);
	m_shader.SetVector3("light.ambient", Vector3(0.2f));
	m_shader.SetVector3("light.diffuse", Vector3(0.5f));
	m_shader.SetVector3("light.specular", Vector3(1.0f));
	m_shader.SetVector3("material.ambient", Vector3(1.0f, 0.5f, 0.31f));
	m_shader.SetVector3("material.diffuse", Vector3(1.0f, 0.5f, 0.31f));
	m_shader.SetVector3("material.specular", Vector3(0.5f, 0.5f, 0.5f));
	m_shader.SetFloat("material.shininess", 32.0f);
	m_shader.SetMatrix4("projection", camera.GetProjectionMatrix(aspectRatio));
	m_shader.SetMatrix4("view", camera.GetViewMatrix());
	m_shader.SetVector3("viewPosition", camera.GetPosition());

	Matrix4 modelMatrix{ Matrix4(1.0f) };
	m_shader.SetMatrix4("model", modelMatrix);

	glBindVertexArray(m_VAO);
	glDrawArrays(GL_TRIANGLES, 0, 36);

	m_lightShader.Use();
	m_lightShader.SetMatrix4("projection", camera.GetProjectionMatrix(aspectRatio));
	m_lightShader.SetMatrix4("view", camera.GetViewMatrix());
	modelMatrix = Matrix4(1.0f);
	modelMatrix = glm::translate(modelMatrix, lightPosition);
	modelMatrix = glm::scale(modelMatrix, Vector3(0.2f));
	m_lightShader.SetMatrix4("model", modelMatrix);

	glBindVertexArray(m_lightVAO);
	glDrawArrays(GL_TRIANGLES, 0, 36);
}
