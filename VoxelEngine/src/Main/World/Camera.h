#pragma once

namespace Dark {

	class Camera {

	private:
		glm::vec3 m_pos{};
		glm::vec3 m_dir{};
		glm::vec3 m_target{};
		glm::vec3 m_up{};
		glm::vec3 m_right{};
		glm::vec3 m_front{};

		float speed{};

		float yaw{}, pitch{}; //yaw = x axis/zaxis, pitch = y axis;
		//mouse vars
		float m_mouseX{}, m_mouseY{};
		float m_lastMouseX{}, m_lastMouseY{};

		float m_mouseSensi{};

		bool m_mouseLocked{};

		glm::mat4 m_view{};


	public:
		Camera(float cx, float cy, float cz, float speed, float sensi);

		void Move();

		void Rotate();

		void OnUpdate();

		inline const glm::mat4& getLookAt() { return m_view; }

		inline const glm::vec3& GetPos() { return m_pos; };

	};

};
