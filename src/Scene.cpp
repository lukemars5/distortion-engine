#include "Scene.h"

#include "Entity.h"
#include "MeshRenderer.h"
#include "ModelLoader.h"
#include "Transform.h"

void Scene::Initialise()
{
	ModelLoader::GetInstance();

	Entity* backpack { CreateEntity("backpack") };
	Transform& transform{ *backpack->AddComponent<Transform>() };
	transform.SetPosition(Vector3(0.0f, 0.0f, -15.0f));
	backpack->AddComponent<MeshRenderer>(ModelLoader::GetInstance().GetModel("backpack"));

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
