#include "pch.h"
#include "World.h"

#include "VoxelData.h"

#include "Main/OpenGL/TextureArray/TextureArr.h"

#include "Chunk.h"
#include "Main/OpenGL/Shader/Shader.h"

#include "Camera.h"

#include "Main/Core/Log.h"

#include "FrustumX.h"

#include "ImGui/imgui.h"

namespace Dark {

	World::World(int renderDist) : renderDistance{ renderDist } {

		//texture loading
		m_textureArray = std::make_unique<TextureArr>(Cube::getTexFilePath(), 16, 16);

		//world shader
		m_WorldShader = std::make_unique<Shader>("res/Shader/shader.glsl");

		m_WorldShader->Bind();
		m_WorldShader->SetUniform3f("light.direction", 1.0f, -1.0f, 0.0f);
		m_WorldShader->SetUniform3f("light.ambient", 0.35f, 0.35f, 0.35f);
		m_WorldShader->SetUniform3f("light.diffuse", 0.8f, 0.8f, 0.8f);

		m_WorkerThread = std::thread(&World::WorkerThreadLoop, this);

		//projection matrix
		projection = glm::perspective(glm::radians(90.0f), 960.0f / 540.0f, 0.1f, 1000.0f);

		//frustum
		m_Frustum = std::make_unique<FrustumX>();
	}

	World::~World() {
		m_IsRunning = false;
		if (m_WorkerThread.joinable()) m_WorkerThread.join();
	}

	void World::Update(const std::unique_ptr<Camera>& camera) {

		static int scanThrottle{};
		scanThrottle++;

		if (scanThrottle >= 5) {
			scanThrottle = 0;

			glm::ivec2 playerChunkPos{ WorldToChunkPos(camera->GetPos()) };

			//unload pass
			int unLoadBoundary{ renderDistance + 2 };
			std::vector<glm::ivec2> chunksToRemove{};

			for (const auto& [pos, chunk] : m_ActiveChunks) {

				int dx{ std::abs(pos.x - playerChunkPos.x) }; //distance always positive
				int dz{ std::abs(pos.y - playerChunkPos.y) };

				if (dx > unLoadBoundary || dz > unLoadBoundary) {
					chunksToRemove.push_back(pos);
				}
			}

			for (const auto& posToRem : chunksToRemove) {
				m_ActiveChunks.erase(posToRem);

				m_ChunksInRequest.erase(posToRem);
			}
			//

			std::vector<glm::ivec2> spiralList{ GenSpirtalPattern(renderDistance) };

			for (const auto& spiralOffset : spiralList) {

				glm::ivec2 targetChunkPos{ playerChunkPos.x + spiralOffset.x, playerChunkPos.y + spiralOffset.y};

				auto chunkIT{ m_ActiveChunks.find(targetChunkPos) };

				bool ifChunkExists{ chunkIT != m_ActiveChunks.end() };

				bool ifChunkInRequest{ m_ChunksInRequest.find(targetChunkPos) != m_ChunksInRequest.end() };

				if (!ifChunkExists && !ifChunkInRequest) {

					m_ChunksInRequest.insert(targetChunkPos);

					ChunkBuildRequest request{ targetChunkPos };

					m_RequestQueue.Push(request);
				}
				else if (ifChunkExists && !ifChunkInRequest && !chunkIT->second->IsMeshBuilt()) {
					auto n{ m_ActiveChunks.find(targetChunkPos + glm::ivec2{0, 1}) };
					auto s{ m_ActiveChunks.find(targetChunkPos + glm::ivec2{0, -1}) };
					auto e{ m_ActiveChunks.find(targetChunkPos + glm::ivec2{1, 0}) };
					auto w{ m_ActiveChunks.find(targetChunkPos + glm::ivec2{-1, 0}) };

					if (n != m_ActiveChunks.end() && s != m_ActiveChunks.end() &&
						e != m_ActiveChunks.end() && w != m_ActiveChunks.end()) {

						m_ChunksInRequest.insert(targetChunkPos);

						ChunkBuildRequest meshReq{ targetChunkPos };
						meshReq.isRebuilt = true;
						meshReq.exBlocks = chunkIT->second->GetBlockVector();

						meshReq.northBorder.hasData = true;
						n->second->CopyEdgeZ(0, meshReq.northBorder.blocks, meshReq.northBorder.hasData);

						meshReq.southBorder.hasData = true;
						s->second->CopyEdgeZ(15, meshReq.southBorder.blocks, meshReq.southBorder.hasData);

						meshReq.eastBorder.hasData = true;
						e->second->CopyEdgeX(0, meshReq.eastBorder.blocks, meshReq.eastBorder.hasData);

						meshReq.westBorder.hasData = true;
						w->second->CopyEdgeX(15, meshReq.westBorder.blocks, meshReq.westBorder.hasData);

						m_RequestQueue.Push(meshReq);
					}
				}
			}
		}

		int uploadPerFrame{};

		while (uploadPerFrame < 20) {

			uploadPerFrame++;

			ChunkMeshResult finalMesh;

			if (!m_CompletedQueue.Pop(finalMesh)) continue;

			auto chunkExistIT{ m_ActiveChunks.find(finalMesh.m_ChunkPos) };

			if (chunkExistIT != m_ActiveChunks.end()) {
				chunkExistIT->second->SetBlocks(std::move(finalMesh.blocks));
				if (finalMesh.isRebuilt) {
					chunkExistIT->second->UploadVertexDataToGpu(finalMesh.vertices, finalMesh.indices);
					chunkExistIT->second->SetMeshBuilt(true);
				}

			}
			else {
				std::unique_ptr<Chunk> newChunk{ std::make_unique<Chunk>(finalMesh.m_ChunkPos.x, finalMesh.m_ChunkPos.y) };

				newChunk->UploadVertexDataToGpu(finalMesh.vertices, finalMesh.indices);

				newChunk->SetBlocks(std::move(finalMesh.blocks));

				m_ActiveChunks[finalMesh.m_ChunkPos] = std::move(newChunk);
			}

			m_ChunksInRequest.erase(finalMesh.m_ChunkPos);

		}

	}

	void World::Render(const std::unique_ptr<Camera>& camera) {

		m_WorldShader->Bind();

		m_textureArray->Bind(0);

		m_WorldShader->SetUniform1i("u_Textures", 0);

		glm::mat4 MVP{  projection * camera->getLookAt() };

		m_Frustum->Update(MVP);

		m_WorldShader->SetUniformMatrix4f("u_MVP", MVP);

		//front to back sorting
		struct ChunkRender {
			Chunk* chunk;
			glm::ivec2 chunkPos;
			float distanceSq;
		};

		const glm::vec3& cameraPos{ camera->GetPos() };

		std::vector<ChunkRender> visibleChunks{};
		visibleChunks.reserve(m_ActiveChunks.size());

		//distance culling
		glm::ivec2 playerChunkPos{ WorldToChunkPos(camera->GetPos()) };

		for (const auto& [pos, chunk] : m_ActiveChunks) {

			int dx{ std::abs(pos.x - playerChunkPos.x) };
			int dz{ std::abs(pos.y - playerChunkPos.y) };

			if (dx <= renderDistance && dz <= renderDistance) {
				if (chunk->IsMeshBuilt()) {
					if (m_Frustum->IsVisibile(pos, 0.0f, 256.0f)) {

						float chunkWorldCenterX{ (pos.x * 16.0f) + 8.0f };
						float chunkWorldCenterZ{ (pos.y * 16.0f) + 8.0f };
						
						float distX{ (chunkWorldCenterX - cameraPos.x) };
						float distZ{ (chunkWorldCenterZ - cameraPos.z) };

						float distsq{ (distX * distX) + (distZ * distZ) };
						
						visibleChunks.push_back({ chunk.get(), pos, distsq });
					}
				}
			}
		}

		//sort pass based on distance of chunk's center from camera(front to back sorting)
		std::sort(visibleChunks.begin(), visibleChunks.end(), [](const ChunkRender& a, const ChunkRender& b) {
			return a.distanceSq < b.distanceSq;
		});

		//render pass
		for (const auto& chunk : visibleChunks) {

			glm::vec2 chunkPos{
				static_cast<float>(chunk.chunkPos.x) * 16.0f, static_cast<float>(chunk.chunkPos.y) * 16.0f
			};

			m_WorldShader->SetUniformVec2f("u_ChunkPos", chunkPos);

			chunk.chunk->RenderChunk();
		}

	}

	void World::WorkerThreadLoop() {
		while (m_IsRunning) {

			ChunkBuildRequest request;

			if (!m_RequestQueue.Pop(request)) {
				std::this_thread::sleep_for(std::chrono::milliseconds(5));
				continue;
			}

			Chunk tempChunk{ request.m_ChunksPos.x, request.m_ChunksPos.y };

			if (request.isRebuilt && !request.exBlocks.empty()) {
				tempChunk.SetBlocks(std::move(request.exBlocks));
			}
			else {
				tempChunk.GenTerrain();
			}

			ChunkMeshResult result;
			result.m_ChunkPos = request.m_ChunksPos;
			result.isRebuilt = request.isRebuilt;

			if(result.isRebuilt) tempChunk.BuildMesh(result.vertices, result.indices, request);

			result.blocks = std::move(tempChunk.GetBlockVector());

			m_CompletedQueue.Push(std::move(result));
		}
	}

	//im gui
	void World::OnImGui() {

		//FPS
		ImGui::Text("%.1f FPS", ImGui::GetIO().Framerate);

		//Camera
		if (ImGui::CollapsingHeader("Camera")) {

			ImGui::Indent(0.5f);

			//RenderDist
			ImGui::SliderInt(" :RenderDist", &renderDistance, 0, 64);

			//FOV
			static float fov{ 90.0f };
			if (ImGui::SliderFloat(" :FOV", &fov, 30.0f, 120.0f)) {
				projection = glm::perspective(glm::radians(fov), 960.0f / 540.0f, 0.1f, 1000.0f);
			}


			ImGui::Unindent();
		}
	}

}
