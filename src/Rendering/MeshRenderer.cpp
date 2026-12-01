#include "MeshRenderer.h"

#include "Entity.h"
#include "Renderer.h"
#include "Transform.h"

MeshRenderer::MeshRenderer(Model* model) : m_model(model) {}

void MeshRenderer::Render(Renderer& renderer)
{
	renderer.DrawModel(*m_model, m_owner->GetComponent<Transform>()->GetTransformMatrix());
}

Model* MeshRenderer::GetModel() const
{
	return m_model;
}
