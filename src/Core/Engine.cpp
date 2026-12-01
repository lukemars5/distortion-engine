#include "Distortion/Core/Engine.h"

#include <iostream>
#include <random>
#include <string>

#include <glad/gl.h>

#include "Distortion/Utilities/Constants.h"
#include "Distortion/Scene/Entity.h"
#include "Distortion/Assets/ModelLoader.h"
#include "Distortion/Scene/Transform.h"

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

	ModelLoader loader;
	ModelAsset asset{ loader.Load("assets/models/backpack/backpack.obj") };
	Model* backpack = new Model(asset);

	constexpr int rows{ 5 };
	constexpr int columns{ 5 };
	constexpr float spacing{ 5.0f };

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> rotationDistribution(0.0f, 360.0f);

	for (int i = 0; i < rows; ++i)
	{
		for (int j = 0; j < columns; ++j)
		{
			const float x{ j * spacing - (columns * spacing) / 2.0f };
			const float y{ i * spacing - (rows * spacing) / 2.0f };

			Entity* entity{ m_scene.CreateEntity("backpack_" + std::to_string(i) + "_" + std::to_string(j)) };

			Transform& transform{ *entity->AddComponent<Transform>()};
			transform.SetPosition(Vector3(x, y, -15.0f));

			Vector3 rotationAngles{ Vector3(glm::radians(rotationDistribution(gen)), glm::radians(rotationDistribution(gen)), glm::radians(rotationDistribution(gen))) };
			transform.SetRotation(Quaternion(rotationAngles));

			entity->AddComponent<MeshRenderer>(backpack);
		}
	}

	asset = loader.Load("assets/models/glock.fbx");
	Model* gun{ new Model(asset) };
	Entity* entity{ m_scene.CreateEntity("gun_")};
	Transform& transform{ *entity->AddComponent<Transform>()};
	transform.SetPosition(Vector3(-10.0f, 0.0f, 0.0f));
	transform.SetScale(Vector3(0.1f));
	entity->AddComponent<MeshRenderer>(gun);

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

	delete gun;
	gun = nullptr;
}

void Engine::ProcessInput(const float deltaTime)
{
	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(m_window.GetWindow(), true);
	}

	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_TAB) == GLFW_PRESS && !m_wireframePressed)
	{
		m_renderWireframe = !m_renderWireframe;
		m_wireframePressed = true;

		glPolygonMode(GL_FRONT_AND_BACK, m_renderWireframe ? GL_LINE : GL_FILL);
	}
	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_TAB) == GLFW_RELEASE)
	{
		m_wireframePressed = false;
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
