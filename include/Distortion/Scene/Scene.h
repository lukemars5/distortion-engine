#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Distortion/Scene/Entity.h"

class Renderer;

class Scene
{
public:
	template<typename... Args>
	Entity* CreateEntity(Args&&... args);

	void Initialise();
	void Update(float deltaTime);
	void Render(Renderer& renderer);

	Entity* GetEntity(const std::string& name) const;

private:
	std::vector<std::unique_ptr<Entity>> m_entities;
};

template<typename ... Args>
Entity* Scene::CreateEntity(Args&&... args)
{
	auto entity{ std::make_unique<Entity>(std::forward<Args>(args)...) };

	Entity* entityPtr{ entity.get() };
	m_entities.push_back(std::move(entity));
	return entityPtr;
}
