#pragma once

#include "pch.h"

#include "BlockType.h"

namespace Dark {

	struct Vertex {

		uint32_t data;

	};

	struct ChunkBorderData {
		bool hasData{ false };

		std::vector<BlockType> blocks{};
	};

	struct ChunkBuildRequest {
		glm::ivec2 m_ChunksPos; //(Chunkx and chunkz)
		bool isRebuilt{ false };

		std::vector<BlockType> exBlocks{};

		ChunkBorderData eastBorder;
		ChunkBorderData westBorder;
		ChunkBorderData southBorder;
		ChunkBorderData northBorder;
	};

	struct ChunkMeshResult {
		glm::ivec2 m_ChunkPos;
		bool isRebuilt{ false };

		std::vector<Vertex> vertices;
		std::vector<uint32_t> indices;
		std::vector<BlockType> blocks;
	};

}