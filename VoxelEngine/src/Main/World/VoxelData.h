#pragma once

namespace Dark {

	class Cube {

	public:

		enum class Face {
			FRONT = 0,
			BACK = 1,
			LEFT = 2,
			RIGHT = 3,
			TOP = 4,
			BOTTOM = 5
		};

	private:

		static std::vector<glm::vec3> vertexCoords;
		static std::vector<uint32_t> indices;
		static std::vector<glm::vec2> textureCoords;
		static std::vector<glm::vec3> normals;

		static std::vector<std::string> s_TexFilePath;

	public:

		static inline const std::vector<glm::vec3>& getVertexCoords() { return vertexCoords; };
		static inline const std::vector<glm::vec3>& getVertexNormals()  { return normals; }
		static inline const std::vector<glm::vec2>& getTextureCoords() { return textureCoords; }
		static inline const std::vector<uint32_t>& getIndices() { return indices; }

		static inline const std::vector<std::string>& getTexFilePath() { return s_TexFilePath; }

		static inline const glm::vec3& getFaceVertexCoords(Face face, int vertexIndex) {
			const int faceOffset{ static_cast<int>(face) * 4 };
			return getVertexCoords().at(faceOffset + vertexIndex);
		}

		static inline const glm::vec2& getFaceUVCoords(Face face, int uvCoordIndex) {
			const int faceOffset{ static_cast<int>(face) * 4 };
			return getTextureCoords().at(faceOffset + uvCoordIndex);
		}
	};

}
