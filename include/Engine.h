#pragma once

#include "Renderer.h"
#include "Window.h"

class Engine
{
public:
	Engine();

	void Run();

private:
	void ProcessInput() const;

	Window m_window;
	Renderer m_renderer;
};
