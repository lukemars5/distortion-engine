#include "Renderer.h"

#include <glad/gl.h>

void Renderer::Initialise(const int width, const int height)
{
	glViewport(0, 0, width, height);
}

void Renderer::Clear()
{
	glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::Render() {}
