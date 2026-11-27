#pragma once

#include <GLFW/glfw3.h>

#include "Constants.h"

inline float lastX{ kScreenWidth / 2.0f };
inline float lastY{ kScreenHeight / 2.0f };

class Window
{
public:
	Window() = delete;
	Window(int width, int height, const char* title);

	void SwapBuffers() const;

	GLFWwindow* GetWindow() const;

private:
	static void FramebufferSizeCallback(GLFWwindow* window, int width, int height);
	static void MouseCallback(GLFWwindow* window, double xPosition, double yPosition);

	GLFWwindow* m_window;
};
