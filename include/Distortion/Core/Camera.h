#pragma once

#include "Distortion/Maths/Maths.h"

class Camera
{
public:
	Camera();

	void MoveForward(float deltaTime);
	void MoveBackward(float deltaTime);
	void MoveRight(float deltaTime);
	void MoveLeft(float deltaTime);
	void ProcessMouseMovement(float xOffset, float yOffset);

	Vector3 GetPosition() const;
	Matrix4 GetViewMatrix() const;
	Matrix4 GetProjectionMatrix(float aspectRatio) const;

private:
	void UpdateCameraVectors();

	Vector3 m_position{ Vector3(0.0f, 0.0f, 3.0f) };
	Vector3 m_forward{ Vector3(0.0f, 0.0f, -1.0f) };
	Vector3 m_up{ Vector3(0.0f, 1.0f, 0.0f) };
	Vector3 m_right{ Vector3(1.0f, 0.0f, 0.0f) };

	float m_yaw{ -90.0f };
	float m_pitch{ 0.0f };
	float m_speed{ 10.0f };
	float m_sensitivity{ 0.1f };
};
