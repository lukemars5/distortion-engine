#include "Distortion/Scene/Component.h"

void Component::Initialise() {}
void Component::Update(float deltaTime) {}
void Component::Render(Renderer&) {}

void Component::SetOwner(Entity* entity)
{
	m_owner = entity;
}

Entity* Component::GetOwner() const
{
	return m_owner;
}
