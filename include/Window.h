#pragma once

#include <GLFW/glfw3.h>

class Window
{
public:
	Window() = delete;
	Window(int width, int height, const char* title);

	void SwapBuffers() const;

	GLFWwindow* GetWindow() const;

private:
	static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);

	GLFWwindow* m_window;
};
