#pragma once

#include <GLFW/glfw3.h>

#include "Distortion/Utilities/Constants.h"

inline float lastX{ kScreenWidth / 2.0f };
inline float lastY{ kScreenHeight / 2.0f };

class Window
{
public:
	Window() = delete;
	Window(int width, int height, const char* title);
	~Window();

	void SwapBuffers() const;

	GLFWwindow* GetWindow() const;

private:
	GLFWwindow* m_window;
};
