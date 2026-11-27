#include "Engine.h"

#include <iostream>

#include <glad/gl.h>

#include "Constants.h"

 Engine::Engine() : m_window(kScreenWidth, kScreenHeight, "OpenGL 3.3") {}

 void Engine::Run()
{
	if (!gladLoadGL(glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD" << std::endl;
		return;
	}

 	m_renderer.Initialise(kScreenWidth, kScreenHeight);

 	while (!glfwWindowShouldClose(m_window.GetWindow()))
 	{
 		ProcessInput();

 		m_renderer.Clear();
 		m_renderer.Render();

 		m_window.SwapBuffers();
 		glfwPollEvents();
 	}
}

 void Engine::ProcessInput() const
 {
 	if (glfwGetKey(m_window.GetWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
 	{
 		glfwSetWindowShouldClose(m_window.GetWindow(), true);
 	}
 }
