#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Component.h"
#include "Transform.h"

struct EntityConfig
{
	std::string name{ "Entity" };
	std::string model;
	TransformData transform;
};

class Entity
{
public:
	explicit Entity(const std::string& name);

	template<typename T, typename... Args>
	T* AddComponent(Args&&... args);

	template<typename T>
	T* GetComponent();

	template<typename T>
	bool RemoveComponent();

	void Initialise();
	void Update(float deltaTime);
	void Render(Renderer& renderer);

	const std::string& GetName() const;
	bool IsActive() const;
	void SetActive(bool isActive);

private:
	std::string m_name;
	bool m_isActive{ true };
	std::vector<std::unique_ptr<Component>> m_components;
};

template<typename T, typename... Args>
T* Entity::AddComponent(Args&&... args)
{
	static_assert(std::is_base_of_v<Component, T>, "T must derive from Component");

	auto component{ std::make_unique<T>(std::forward<Args>(args)...) };
	T* componentPtr{ component.get() };
	component->SetOwner(this);
	m_components.push_back(std::move(component));
	return componentPtr;
}

template<typename T>
T* Entity::GetComponent()
{
	for (std::unique_ptr<Component>& component : m_components)
	{
		if (T* result = dynamic_cast<T*>(component.get()))
		{
			return result;
		}
	}
	return nullptr;
}

template<typename T>
bool Entity::RemoveComponent()
{
	for (auto it = m_components.begin(); it != m_components.end(); ++it)
	{
		if (dynamic_cast<T*>(it->get()))
		{
			m_components.erase(it);
			return true;
		}
	}
	return false;
}
