#pragma once

#include <glm/detail/type_quat.hpp>

#include "Component.h"
#include "Maths.h"

struct TransformData
{
	Vector3 position{};
	Vector3 rotation{};
	Vector3 scale{ Vector3(1.0f) };
};

class Transform : public Component
{
public:
	void SetPosition(const Vector3& position);
	void SetRotation(const Quaternion& rotation);
	void SetScale(const Vector3& scale);

	Vector3 GetPosition() const;
	Quaternion GetRotation() const;
	Vector3 GetScale() const;
	Matrix4 GetTransformMatrix() const;

private:
	Vector3 m_position{ Vector3(0.0f) };
	Quaternion m_rotation{ Quaternion(1.0f, 0.0f, 0.0f, 0.0f) };
	Vector3 m_scale{ Vector3(1.0f) };

	mutable Matrix4 m_transformMatrix{ Matrix4(1.0f) };
	mutable bool m_transformDirty{ true };
};
