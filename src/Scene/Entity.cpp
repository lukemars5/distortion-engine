#include "Distortion/Scene/Entity.h"

#include <string>

#include "Distortion/Scene/Component.h"


Entity::Entity(const std::string& name) : m_name(name) {}

void Entity::Initialise()
{
	for (std::unique_ptr<Component>& component : m_components)
	{
		component->Initialise();
	}
}

void Entity::Update(float deltaTime)
{
	if (!m_isActive) return;

	for (std::unique_ptr<Component>& component : m_components)
	{
		component->Update(deltaTime);
	}
}

void Entity::Render(Renderer& renderer)
{
	if (!m_isActive) return;

	for (std::unique_ptr<Component>& component : m_components)
	{
		component->Render(renderer);
	}
}

const std::string& Entity::GetName() const
{
	return m_name;
}

bool Entity::IsActive() const
{
	return m_isActive;
}

void Entity::SetActive(bool isActive)
{
	m_isActive = isActive;
}

