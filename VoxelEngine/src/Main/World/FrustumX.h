#pragma once

namespace Dark {

	struct FrustumPlaneX {
		glm::vec3 normal{};
		float distance{};

		void Normalize();

		bool isInFront(const glm::vec3& minPoint, const glm::vec3& maxPoint);
	};

	class FrustumX
	{

	private:
		std::array<FrustumPlaneX, 6> frustumPlanes{};

	public:

		void Update(const glm::mat4& mvp);

		bool IsVisibile(const glm::ivec2& pos, float minHeight = 0.0f, float maxHeight = 256.0f);

	};

}
