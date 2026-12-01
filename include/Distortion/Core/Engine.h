#pragma once

#include "Camera.h"
#include "Renderer.h"
#include "Scene.h"
#include "Window.h"

class Engine
{
public:
	Engine();

	void Run();

private:
	void ProcessInput(float deltaTime);

	static void MouseCallback(GLFWwindow* window, double xPosition, double yPosition);

	Window m_window;
	Camera m_camera;
	Renderer m_renderer;
	Scene m_scene;

	float m_lastFrame{};
	float m_lastX{ kScreenWidth / 2.0f };
	float m_lastY{ kScreenHeight / 2.0f };
	bool m_firstMouse{ true };
	bool m_renderWireframe{};
	bool m_wireframePressed{};
};
