#include "Engine.h"

#include <iostream>

#include <glad/gl.h>

#include "Constants.h"
#include "Entity.h"
#include "Transform.h"

Engine::Engine() : m_window(kScreenWidth, kScreenHeight, "OpenGL 3.3")
{
	glfwSetWindowUserPointer(m_window.GetWindow(), this);
	glfwSetCursorPosCallback(m_window.GetWindow(), MouseCallback);
}

void Engine::Run()
{
	if (!gladLoadGL(glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD" << std::endl;
		return;
	}

	m_renderer.Initialise(kScreenWidth, kScreenHeight);

	Model* backpack{ new Model("assets/models/backpack.obj") };
	Entity* entity_0{ m_scene.CreateEntity("backpack_0") };
	Transform* transform{ entity_0->AddComponent<Transform>()};
	transform->SetPosition(Vector3(0.0f, 0.0f, -15.0f));
	entity_0->AddComponent<MeshRenderer>(backpack);

	Entity* entity_1{ m_scene.CreateEntity("backpack_1") };
	transform = entity_1->AddComponent<Transform>();
	transform->SetPosition(Vector3(5.0f, 0.0f, -15.0f));
	entity_1->AddComponent<MeshRenderer>(backpack);

	m_scene.Initialise();

	while (!glfwWindowShouldClose(m_window.GetWindow()))
	{
		const float currentFrame{ static_cast<float>(glfwGetTime()) };
		const float deltaTime{ currentFrame - m_lastFrame };
		m_lastFrame = currentFrame;

		ProcessInput(deltaTime);
		m_scene.Update(deltaTime);

		m_renderer.Clear();

		m_renderer.BeginScene(m_camera, static_cast<float>(kScreenWidth) / static_cast<float>(kScreenHeight));
		m_scene.Render(m_renderer);

		m_window.SwapBuffers();
		glfwPollEvents();
	}

	delete backpack;
	backpack = nullptr;
}

void Engine::ProcessInput(const float deltaTime)
{
	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(m_window.GetWindow(), true);
	}

	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_Q) == GLFW_PRESS)
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
	}
	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_E) == GLFW_PRESS)
	{
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_W) == GLFW_PRESS)
	{
		m_camera.MoveForward(deltaTime);
	}
	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_S) == GLFW_PRESS)
	{
		m_camera.MoveBackward(deltaTime);
	}

	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_A) == GLFW_PRESS)
	{
		m_camera.MoveLeft(deltaTime);
	}
	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_D) == GLFW_PRESS)
	{
		m_camera.MoveRight(deltaTime);
	}
}

void Engine::MouseCallback(GLFWwindow* window, const double xPosition, const double yPosition)
{
	Engine* engine{ static_cast<Engine*>(glfwGetWindowUserPointer(window)) };
	if (!engine) return;

	const float xPositionF{ static_cast<float>(xPosition) };
	const float yPositionF{ static_cast<float>(yPosition) };

	if (engine->m_firstMouse)
	{
		engine->m_lastX = xPositionF;
		engine->m_lastY = yPositionF;
		engine->m_firstMouse = false;
	}

	const float xOffset{ xPositionF - engine->m_lastX };
	const float yOffset{ engine->m_lastY - yPositionF };

	engine->m_lastX = xPositionF;
	engine->m_lastY = yPositionF;

	engine->m_camera.ProcessMouseMovement(xOffset, yOffset);
}
