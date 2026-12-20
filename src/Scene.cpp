#include "Scene.h"

#include <random>

#include "Entity.h"
#include "MeshRenderer.h"
#include "ModelLoader.h"
#include "Transform.h"

void Scene::Initialise()
{
	constexpr int rows{ 5 };
	constexpr int columns{ 5 };
	constexpr float spacing{ 5.0f };

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> rotationDistribution(0.0f, 360.0f);

	for (int i = 0; i < rows; ++i)
	{
		for (int j = 0; j < columns; ++j)
		{
			const float x{ j * spacing - (columns * spacing) / 2.0f };
			const float y{ i * spacing - (rows * spacing) / 2.0f };

			Entity* entity{ CreateEntity("backpack_" + std::to_string(i) + "_" + std::to_string(j)) };

			Transform& transform{ *entity->AddComponent<Transform>()};
			transform.SetPosition(Vector3(x, y, -15.0f));

			Vector3 rotationAngles{ Vector3(glm::radians(rotationDistribution(gen)), glm::radians(rotationDistribution(gen)), glm::radians(rotationDistribution(gen))) };
			transform.SetRotation(Quaternion(rotationAngles));

			entity->AddComponent<MeshRenderer>(ModelLoader::GetInstance().GetModel("backpack"));
		}
	}

	Entity* plane{ CreateEntity("plane") };
	Transform& transform{ *plane->AddComponent<Transform>() };
	transform.SetPosition(Vector3(0.0f, -5.0f, 0.0f));
	transform.SetScale(Vector3(10.0f));
	plane->AddComponent<MeshRenderer>(ModelLoader::GetInstance().GetModel("plane"));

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
