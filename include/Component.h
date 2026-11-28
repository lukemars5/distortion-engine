#pragma once

class Entity;

class Component
{
public:
	virtual ~Component() = default;

	virtual void Initialise();
	virtual void Update(float deltaTime);
	virtual void Render();

	void SetOwner(Entity* entity);
	Entity* GetOwner() const;

protected:
	Entity* m_owner{ nullptr };
};
