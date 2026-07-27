#pragma once

#include "VoxelData.h"

#include "BlockType.h"

namespace Dark {

	class VertexArray;
	class ElementBuffer;
	class VertexBufferLayout;
	class VertexBuffer;
	struct Vertex;

	struct ChunkBuildRequest;

	class Chunk
	{

	public:
		static const int WIDTH{ 16 };
		static const int HEIGHT{ 256 };
		static const int DEPTH{ 16 };

	private:
		std::vector<BlockType> m_Blocks{};
		glm::ivec2 m_ChunkPos{};

		bool isMeshBuilt{};

		std::unique_ptr<VertexArray> m_Vao;
		std::unique_ptr<VertexBuffer> m_Vbo;
		std::unique_ptr<VertexBufferLayout> m_Vbl;
		std::unique_ptr<ElementBuffer> m_Ebo;

	public:
		Chunk(int cx, int cz);
		~Chunk();


		void GenTerrain();
		void BuildMesh(std::vector<Vertex>& outVertices, std::vector<uint32_t>& outIndices, const ChunkBuildRequest& req);

		void UploadVertexDataToGpu(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices);

		void RenderChunk();

		//getter for block data vector
		inline const std::vector<BlockType>& GetBlockVector() { return m_Blocks; }

		//helper public functions
		inline void CopyEdgeX(int targetX, std::vector<BlockType>& dest, bool& outHasData) const{

			if (m_Blocks.empty()) {
				outHasData = false;
				return;
			}

			dest.resize(HEIGHT * DEPTH);
			for (int z{}; z < DEPTH; ++z) {
				for (int y{}; y < HEIGHT; ++y) {
					dest.at(y + (z * HEIGHT)) = m_Blocks.at(y + (z * HEIGHT) + (targetX * (HEIGHT * DEPTH)));
				}
			}
		}

		inline void CopyEdgeZ(int targetZ, std::vector<BlockType>& dest, bool& outHasData) const{

			if (m_Blocks.empty()) {
				outHasData = false;
				return;
			}

			dest.resize(HEIGHT * WIDTH);
			for (int x{}; x < WIDTH; ++x) {
				for (int y{}; y < HEIGHT; ++y) {
					dest.at(y + (x * HEIGHT)) = m_Blocks.at(y + (targetZ * HEIGHT) + (x * (HEIGHT * DEPTH)));
				}
			}
		}

		inline void SetBlocks(std::vector<BlockType>&& blocks) {
			m_Blocks = std::move(blocks);
		}

		inline void SetMeshBuilt(bool val) { isMeshBuilt = val; }

		inline bool IsMeshBuilt() { return isMeshBuilt; }

	private:
		//helper functions
		inline int GetIndex(int x, int y, int z) const {
			return (y + (z * HEIGHT) + (x * HEIGHT * DEPTH));
		}

		inline BlockType GetBlock(int x, int y, int z) const {
			if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT || z < 0 || z >= DEPTH) {
				return BlockType::AIR;
			}
			return m_Blocks[GetIndex(x, y, z)];
		}

		BlockType GetBlockWithNeighCheck(int x, int y, int z, const ChunkBuildRequest& req);

		void PushFaceVertex(Cube::Face face, std::vector<Vertex>& outVertices, std::vector<uint32_t>& outIndices, const glm::ivec3& worldBlockPos,
			int& indexOffset, int texLayerID);

		inline uint32_t PackVertexData(int x, int y, int z, int u, int v, int w, int faceID) {

			uint32_t ux{ static_cast<uint32_t>(x) };
			uint32_t uy{ static_cast<uint32_t>(y) };
			uint32_t uz{ static_cast<uint32_t>(z) };
			uint32_t uu{ static_cast<uint32_t>(u) };
			uint32_t uv{ static_cast<uint32_t>(v) };
			uint32_t uw{ static_cast<uint32_t>(w) };
			uint32_t uFaceID{ static_cast<uint32_t>(faceID) };
			
			uint32_t packed{};

			packed = packed | (ux & 15u);
			packed = packed | ((uy & 255u) << 4u);
			packed = packed | ((uz & 15u) << 12u);
			packed = packed | ((uu & 1u) << 16u);
			packed = packed | ((uv & 1u) << 17u);
			packed = packed | ((uw & 255u) << 18u);
			packed = packed | ((uFaceID & 7u) << 26u);

			return packed;

		}
	};

}
