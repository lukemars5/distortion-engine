#include "Distortion/Scene/Transform.h"

#include <glm/gtc/quaternion.hpp>

void Transform::SetPosition(const Vector3& position)
{
	m_position = position;
	m_transformDirty = true;
}

void Transform::SetRotation(const Quaternion& rotation)
{
	m_rotation = rotation;
	m_transformDirty = true;
}

void Transform::SetScale(const Vector3& scale)
{
	m_scale = scale;
	m_transformDirty = true;
}

Vector3 Transform::GetPosition() const
{
	return m_position;
}

Quaternion Transform::GetRotation() const
{
	return m_rotation;
}

Vector3 Transform::GetScale() const
{
	return m_scale;
}

Matrix4 Transform::GetTransformMatrix() const
{
	if (m_transformDirty)
	{
		const Matrix4 translation{ glm::translate(Matrix4(1.0f), m_position) };
		const Matrix4 rotation{ glm::mat4_cast(m_rotation) };
		const Matrix4 scale{ glm::scale(Matrix4(1.0f), m_scale) };

		m_transformMatrix = translation * rotation * scale;
		m_transformDirty = false;
	}

	return m_transformMatrix;
}
