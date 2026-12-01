#include "Distortion/Core/Camera.h"

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>

Camera::Camera()
{
	UpdateCameraVectors();
}

void Camera::MoveForward(const float deltaTime)
{
	m_position += m_forward * m_speed * deltaTime;
}

void Camera::MoveBackward(const float deltaTime)
{
	m_position -= m_forward * m_speed * deltaTime;
}

void Camera::MoveRight(const float deltaTime)
{
	m_position += m_right * m_speed * deltaTime;
}

void Camera::MoveLeft(const float deltaTime)
{
	m_position -= m_right * m_speed * deltaTime;
}

void Camera::ProcessMouseMovement(const float xOffset, const float yOffset)
{
	m_yaw += xOffset * m_sensitivity;
	m_pitch += yOffset * m_sensitivity;
	m_pitch = glm::clamp(m_pitch, -90.0f, 90.0f);

	UpdateCameraVectors();
}

Vector3 Camera::GetPosition() const
{
	return m_position;
}

Matrix4 Camera::GetViewMatrix() const
{
	return glm::lookAt(m_position, m_position + m_forward, m_up);
}

Matrix4 Camera::GetProjectionMatrix(const float aspectRatio) const
{
	return glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
}

void Camera::UpdateCameraVectors()
{
	Vector3 forward;
	forward.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
	forward.y = sin(glm::radians(m_pitch));
	forward.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));

	m_forward = glm::normalize(forward);
	m_right = glm::normalize(glm::cross(m_forward, m_up));
}
