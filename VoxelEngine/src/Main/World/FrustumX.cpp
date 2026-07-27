#include "pch.h"
#include "FrustumX.h"

namespace Dark {

	void FrustumPlaneX::Normalize() {
		float len{ glm::length(normal) };
		normal /= len;
		distance /= len;
	}

	bool FrustumPlaneX::isInFront(const glm::vec3& minPoint, const glm::vec3& maxPoint) {

		glm::vec3 positiveVertex{ minPoint };

		if (normal.x >= 0) positiveVertex.x = maxPoint.x;
		if (normal.y >= 0) positiveVertex.y = maxPoint.y;
		if (normal.z >= 0) positiveVertex.z = maxPoint.z;

		return glm::dot(normal, positiveVertex) + distance >= 0.0f;

	}

	void FrustumX::Update(const glm::mat4& mat){
		
		//left plane
		frustumPlanes[0].normal.x = mat[0][3] + mat[0][0];
		frustumPlanes[0].normal.y = mat[1][3] + mat[1][0];
		frustumPlanes[0].normal.z = mat[2][3] + mat[2][0];
		frustumPlanes[0].distance = mat[3][3] + mat[3][0];

		//right plane
		frustumPlanes[1].normal.x = mat[0][3] - mat[0][0];
		frustumPlanes[1].normal.y = mat[1][3] - mat[1][0];
		frustumPlanes[1].normal.z = mat[2][3] - mat[2][0];
		frustumPlanes[1].distance = mat[3][3] - mat[3][0];

		//bottom plane
		frustumPlanes[2].normal.x = mat[0][3] + mat[0][1];
		frustumPlanes[2].normal.y = mat[1][3] + mat[1][1];
		frustumPlanes[2].normal.z = mat[2][3] + mat[2][1];
		frustumPlanes[2].distance = mat[3][3] + mat[3][1];

		//top plane
		frustumPlanes[3].normal.x = mat[0][3] - mat[0][1];
		frustumPlanes[3].normal.y = mat[1][3] - mat[1][1];
		frustumPlanes[3].normal.z = mat[2][3] - mat[2][1];
		frustumPlanes[3].distance = mat[3][3] - mat[3][1];

		//near plane
		frustumPlanes[4].normal.x = mat[0][3] + mat[0][2];
		frustumPlanes[4].normal.y = mat[1][3] + mat[1][2];
		frustumPlanes[4].normal.z = mat[2][3] + mat[2][2];
		frustumPlanes[4].distance = mat[3][3] + mat[3][2];

		//far plane
		frustumPlanes[5].normal.x = mat[0][3] - mat[0][2];
		frustumPlanes[5].normal.y = mat[1][3] - mat[1][2];
		frustumPlanes[5].normal.z = mat[2][3] - mat[2][2];
		frustumPlanes[5].distance = mat[3][3] - mat[3][2];

		for (int i{}; i < 6; ++i) {
			frustumPlanes[i].Normalize();
		}
	}

	bool FrustumX::IsVisibile(const glm::ivec2& pos, float minHeight, float maxHeight) {

		glm::vec3 minBounds{ pos.x * 16, minHeight, pos.y * 16 };
		glm::vec3 maxBounds{ (pos.x * 16) + 16, maxHeight, (pos.y * 16) + 16 };

		for (int i{}; i < 6; ++i) {
			if (!frustumPlanes[i].isInFront(minBounds, maxBounds)) {
				return false;
			}
		}

		return true;

	}

}