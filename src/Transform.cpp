#include "Transform.h"

void Transform::SetPosition(const Vector3& position)
{
	m_position = position;
}

void Transform::SetRotation(const Quaternion& rotation)
{
	m_rotation = rotation;
}

void Transform::SetScale(const Vector3& scale)
{
	m_scale = scale;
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
