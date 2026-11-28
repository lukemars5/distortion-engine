#include "Renderer.h"

#include <filesystem>
#include <iostream>

// External
#include <stb_image.h>
#include <glad/gl.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Model.h"
#include "Shader.h"

void Renderer::Initialise(const int width, const int height)
{
	glViewport(0, 0, width, height);

	std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
	std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;

	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LESS);

	stbi_set_flip_vertically_on_load(true);

	if (!m_shader.Initialise("shaders/vertex.glsl", "shaders/frag.glsl"))
	{
		std::cerr << "Failed to initialise Shader class" << std::endl;
		return;
	}

	m_shader.Use();
}

void Renderer::Clear()
{
	glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render(const Camera& camera, const float aspectRatio)
{
	m_shader.Use();

	m_shader.SetVector3("directionalLight.direction", Vector3(-0.2f, -1.0f, -0.3f));
	m_shader.SetVector3("directionalLight.ambient", Vector3(0.05f));
	m_shader.SetVector3("directionalLight.diffuse", Vector3(0.4f));
	m_shader.SetVector3("directionalLight.specular", Vector3(0.5f));
	m_shader.SetFloat("material.shininess", 32.0f);
	m_shader.SetVector3("viewPosition", camera.GetPosition());

	m_shader.SetMatrix4("projection", camera.GetProjectionMatrix(aspectRatio));
	m_shader.SetMatrix4("view", camera.GetViewMatrix());

	Matrix4 modelMatrix{ Matrix4(1.0f) };
	modelMatrix = glm::translate(modelMatrix, Vector3(0.0f));
	modelMatrix = glm::scale(modelMatrix, Vector3(1.0f));
	m_shader.SetMatrix4("model", modelMatrix);
}

void Renderer::DrawModel(const Model& model, const Matrix4& transform) const
{
	m_shader.SetMatrix4("model", transform);
	model.Draw(m_shader);
}
