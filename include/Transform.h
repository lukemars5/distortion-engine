#pragma once

#include <glm/detail/type_quat.hpp>

#include "Component.h"
#include "Maths.h"

class Transform : public Component
{
public:
	void SetPosition(const Vector3& position);
	void SetRotation(const Quaternion& rotation);
	void SetScale(const Vector3& scale);

	Vector3 GetPosition() const;
	Quaternion GetRotation() const;
	Vector3 GetScale() const;

private:
	Vector3 m_position{ Vector3(0.0f) };
	Quaternion m_rotation{ Quaternion(1.0f, 0.0f, 0.0f, 0.0f) };
	Vector3 m_scale{ Vector3(0.0f) };
};
