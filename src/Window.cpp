#include "Window.h"

#include <iostream>

#include <glad/gl.h>

#include "Renderer.h"

Window::Window(const int width, const int height, const char* title)
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	m_window = glfwCreateWindow(width, height, title, nullptr, nullptr);
	if (m_window == nullptr)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return;
	}

	glfwMakeContextCurrent(m_window);
	glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetFramebufferSizeCallback(m_window, FramebufferSizeCallback);
	glfwSetCursorPosCallback(m_window, MouseCallback);
}

void Window::SwapBuffers() const
{
	glfwSwapBuffers(m_window);
}

GLFWwindow* Window::GetWindow() const
{
	return m_window;
}

void Window::FramebufferSizeCallback(GLFWwindow* window, const int width, const int height)
{
	glViewport(0, 0, width, height);
}

void Window::MouseCallback(GLFWwindow* window, const double xPosition, const double yPosition)
{
	float xOffset = xPosition - lastX;
	float yOffset = lastY - yPosition;
	lastX = xPosition;
	lastY = yPosition;

	constexpr float sensitivity = 0.1f;
	xOffset *= sensitivity;
	yOffset *= sensitivity;

	yaw += xOffset;
	pitch += yOffset;

	if (pitch > 89.0f)
	{
		pitch = 89.0f;
	}
	if (pitch < -89.0f)
	{
		pitch = -89.0f;
	}
}
