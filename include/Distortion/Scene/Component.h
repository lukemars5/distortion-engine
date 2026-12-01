#pragma once

class Renderer;
class Entity;

class Component
{
public:
	virtual ~Component() = default;

	virtual void Initialise();
	virtual void Update(float deltaTime);
	virtual void Render(Renderer&);

	void SetOwner(Entity* entity);
	Entity* GetOwner() const;

protected:
	Entity* m_owner{ nullptr };
};
