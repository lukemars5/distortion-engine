#include "Distortion/Rendering/MeshRenderer.h"

#include "Distortion/Scene/Entity.h"
#include "Distortion/Rendering/Renderer.h"
#include "Distortion/Scene/Transform.h"

MeshRenderer::MeshRenderer(Model* model) : m_model(model) {}

void MeshRenderer::Render(Renderer& renderer)
{
	renderer.DrawModel(*m_model, m_owner->GetComponent<Transform>()->GetTransformMatrix());
}

Model* MeshRenderer::GetModel() const
{
	return m_model;
}
