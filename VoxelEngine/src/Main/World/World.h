#pragma once

#include "ThreadSafeQueue/ThreadSafeQueue.h"

#include "ChunkRequests.h"

#include <glm/gtx/hash.hpp>

namespace Dark {

	class Shader;
	class TextureArr;
	class Chunk;
	class Camera;
	class FrustumX;

	class World
	{

	private:
		std::unordered_map<glm::ivec2, std::unique_ptr<Chunk>> m_ActiveChunks{};

		//Thread HighWays
		ThreadSafeQueue<ChunkBuildRequest> m_RequestQueue;
		ThreadSafeQueue<ChunkMeshResult> m_CompletedQueue;

		std::atomic<bool> m_IsRunning{ true }; //to tell the worker thread to safely shutdown

		//texture
		std::unique_ptr<TextureArr> m_textureArray{};

		//world shader
		std::unique_ptr<Shader> m_WorldShader{};

		//projection matrix
		glm::mat4 projection{};

		//world render distance
		int renderDistance{};

		//frustum
		std::unique_ptr<FrustumX> m_Frustum{};

		//chunks in flight(build request check)
		std::unordered_set<glm::ivec2> m_ChunksInRequest{};
	
		//worker thread for chunk generation!
		std::thread m_WorkerThread;

	public:
		World(int renderDist);
		~World();

		void Update(const std::unique_ptr<Camera>& camera);
		void Render(const std::unique_ptr<Camera>& camera);

		void OnImGui();

		//helper function
		inline glm::ivec2 WorldToChunkPos(const glm::vec3& wPos) {
			int ChunkX{ static_cast<int>(std::floorf(wPos.x / 16.0f)) };
			int ChunkZ{ static_cast<int>(std::floorf(wPos.z / 16.0f )) };

			return glm::ivec2{ ChunkX, ChunkZ };
		}

		inline std::vector<glm::ivec2> GenSpirtalPattern(int renderDist) {

			std::vector<glm::ivec2> spiralList{};

			spiralList.push_back({ 0, 0 });

			for (int d{ 1 }; d <= renderDist; ++d) {
				for (int x{ -d }; x <= d; ++x) { //left to right(top row)
					spiralList.push_back({ x, -d });
				}
				for (int z{ -d + 1 }; z <= d; ++z) { //top to bottom(right column)
					spiralList.push_back({ d, z });
				}
				for (int x{ d - 1 }; x >= -d; --x) { //right to left(bottom row)
					spiralList.push_back({ x, d });
				}
				for (int z{ d - 1 }; z >= -d; --z) { //bottom to top(left column)
					spiralList.push_back({ -d, z });
				}
			}

			return spiralList;
		}

	private:
		void WorkerThreadLoop();
	};
}
