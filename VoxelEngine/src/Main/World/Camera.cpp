#include "pch.h"
#include "Camera.h"

#include "Main/Core/EventSys/InputEvent.h"

#include "GLFW/glfw3.h"

namespace Dark {

	Camera::Camera(float cx, float cy, float cz, float speed, float sensi)
		: m_pos{ cx, cy, cz }, speed(speed), m_mouseSensi(sensi) {

		m_target = { 0.0f, 0.0f, 0.0f };
		m_dir = glm::normalize(m_pos - m_target);

		m_up = { 0.0f, 1.0f, 0.0f };
		m_right = glm::normalize(glm::cross(m_up, m_dir));

		m_up = glm::normalize(glm::cross(m_dir, m_right));

		m_front = { 0.0f, 0.0f, -1.0f };

		m_view = glm::lookAt(m_pos, m_pos + m_front, m_up);

		m_up = { 0.0f, 1.0f, 0.0f };
	}

	void Camera::Move() {

		glm::vec3 flatFront{ glm::normalize(glm::vec3{m_front.x, 0.0f, m_front.z}) };

		if (Input::GetKeyPress(GLFW_KEY_W)) m_pos += flatFront * speed;

		if (Input::GetKeyPress(GLFW_KEY_S)) m_pos -= flatFront * speed;

		if (Input::GetKeyPress(GLFW_KEY_D)) m_pos += glm::normalize(glm::cross(m_front, m_up)) * speed;
		
		if (Input::GetKeyPress(GLFW_KEY_A)) m_pos -= glm::normalize(glm::cross(m_front, m_up)) * speed;

		if (Input::GetKeyPress(GLFW_KEY_SPACE)) m_pos.y += speed;

		if (Input::GetKeyPress(GLFW_KEY_LEFT_SHIFT)) m_pos.y -= speed;

		m_view = glm::lookAt(m_pos, m_pos + m_front, m_up);

	}

	void Camera::Rotate() {

		float xOffset = m_mouseX - m_lastMouseX;
		float yOffset = m_lastMouseY - m_mouseY;

		yaw += xOffset * m_mouseSensi;
		pitch += yOffset * m_mouseSensi;

		m_lastMouseX = m_mouseX;
		m_lastMouseY = m_mouseY;

		m_mouseX = Dark::Input::GetMouseCurPosX();
		m_mouseY = Dark::Input::GetMouseCurPosY();

		if (pitch >= 89.0f) pitch = 89.0f;
		else if (pitch <= -89.0f) pitch = -89.0f;

		glm::vec3 direction;

		direction.x = std::cosf(glm::radians(yaw)) * std::cosf(glm::radians(pitch));
		direction.z = std::sinf(glm::radians(yaw)) * std::cosf(glm::radians(pitch));
		direction.y = std::sinf(glm::radians(pitch));

		m_front = glm::normalize(direction);

		m_view = glm::lookAt(m_pos, m_pos + m_front, m_up);

	}

	void Camera::OnUpdate() {
		 
		if (Input::GetKeyPress(GLFW_KEY_LEFT_ALT)) m_mouseLocked = true;
		if (Input::GetKeyPress(GLFW_KEY_RIGHT_ALT)) m_mouseLocked = false;

		Move();
		if (m_mouseLocked) Rotate();

	}


}
