#include "Distortion/Scene/Scene.h"

#include "Distortion/Scene/Entity.h"

void Scene::Initialise()
{
	for (const std::unique_ptr<Entity>& entity : m_entities)
	{
		entity->Initialise();
	}
}

void Scene::Update(float deltaTime)
{
	for (const std::unique_ptr<Entity>& entity : m_entities)
	{
		entity->Update(deltaTime);
	}
}

void Scene::Render(Renderer& renderer)
{
	for (const std::unique_ptr<Entity>& entity : m_entities)
	{
		entity->Render(renderer);
	}
}

Entity* Scene::GetEntity(const std::string& name) const
{
	for (const std::unique_ptr<Entity>& entity : m_entities)
	{
		if (entity->GetName() == name)
		{
			return entity.get();
		}
	}

	return nullptr;
}
