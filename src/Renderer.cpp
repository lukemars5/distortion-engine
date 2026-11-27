#include "Renderer.h"

#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Constants.h"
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

	glGenVertexArrays(1, &m_VAO);
	glBindVertexArray(m_VAO);

	unsigned int VBO{};
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, m_vertices.size() * sizeof(float), m_vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glGenTextures(1, &m_texture_1);
	glBindTexture(GL_TEXTURE_2D, m_texture_1);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int textureWidth;
	int textureHeight;
	int channels;
	stbi_set_flip_vertically_on_load(true);

	unsigned char* data{ stbi_load("assets/textures/wall.jpg", &textureWidth, &textureHeight, &channels, 0) };
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, textureWidth, textureHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data);

	glGenTextures(1, &m_texture_2);
	glBindTexture(GL_TEXTURE_2D, m_texture_2);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	data = stbi_load("assets/textures/awesome_face.png", &textureWidth, &textureHeight, &channels, 0);
	if (data)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, textureWidth, textureHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
	}
	else
	{
		std::cout << "Failed to load texture" << std::endl;
	}
	stbi_image_free(data);

	m_shader.Use();

	m_shader.SetInt("texture_1", 0);
	m_shader.SetInt("texture_2", 1);
}

void Renderer::MoveCameraForward()
{
	m_cameraPosition += m_cameraSpeed * m_cameraFront * m_deltaTime;
}

void Renderer::MoveCameraBack()
{
	m_cameraPosition -= m_cameraSpeed * m_cameraFront * m_deltaTime;
}

void Renderer::MoveCameraLeft()
{
	m_cameraPosition -= glm::normalize(glm::cross(m_cameraFront, m_cameraUp)) * m_cameraSpeed * m_deltaTime;
}

void Renderer::MoveCameraRight()
{
	m_cameraPosition += glm::normalize(glm::cross(m_cameraFront, m_cameraUp)) * m_cameraSpeed * m_deltaTime;
}

void Renderer::Clear()
{
	glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render()
{
	if (!m_VAO) return;
	const float currentTime{ static_cast<float>(glfwGetTime()) };
	m_deltaTime = currentTime - m_lastFrame;
	m_lastFrame = currentTime;

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_texture_1);
	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, m_texture_2);

	const Matrix4 projectionMatrix{ glm::perspective(glm::radians(45.0f), (float)kScreenWidth / (float)kScreenHeight, 0.1f, 100.0f) };
	m_shader.SetMatrix4("projection", projectionMatrix);

	m_shader.Use();

	Vector3 front;
	front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(pitch));
	front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	m_cameraFront = glm::normalize(front);

	Matrix4 viewMatrix{ Matrix4(1.0f) };
	viewMatrix = glm::lookAt(m_cameraPosition, m_cameraPosition + m_cameraFront, m_cameraUp);
	m_shader.SetMatrix4("view", viewMatrix);

	glBindVertexArray(m_VAO);
	for (int i = 0; i < m_cubePositions.size(); ++i)
	{
		Matrix4 modelMatrix{ Matrix4(1.0f) };
		modelMatrix = glm::translate(modelMatrix, m_cubePositions[i]);
		const float angle{ 20.0f * i };
		modelMatrix = glm::rotate(modelMatrix, (float)glfwGetTime() * (glm::radians(angle) + 1), Vector3(0.0f, 0.3f, 0.5f));
		m_shader.SetMatrix4("model", modelMatrix);

		glDrawArrays(GL_TRIANGLES, 0, 36);
	}
}
