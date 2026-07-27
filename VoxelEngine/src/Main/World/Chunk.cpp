#include "pch.h"
#include "Chunk.h"

#include "Main/OpenGL/VertexArray.h"
#include "Main/OpenGL/VertexBuffer.h"
#include "Main/OpenGL/VertexBufferLayout.h"
#include "Main/OpenGL/ElementBuffer.h"

#include "ChunkRequests.h"

#include "Main/Core/Renderer.h"

#include "Camera.h"

namespace Dark {

	Chunk::Chunk(int cx, int cz) 
		: m_ChunkPos{ cx, cz }  {

		m_Blocks.resize(WIDTH * HEIGHT * DEPTH, BlockType::AIR);
		
	}
	
	Chunk::~Chunk() {

	}

	void Chunk::GenTerrain() {

		for (int x{}; x < WIDTH; ++x) {
			for (int z{}; z < DEPTH; ++z) {

				float WorldX{ static_cast<float>(m_ChunkPos.x * WIDTH + x) };
				float WorldZ{ static_cast<float>(m_ChunkPos.y * DEPTH + z) };

				//determines if the its sharp mountains or plain terrain
				float continent{ glm::perlin(glm::vec2(WorldX * 0.002f, WorldZ * 0.002f)) };
				float continentNorm{ (continent + 1.0f) * 0.5f }; //norm it from [-1, 1] to [0, 1]

				float baseNoise{ 0.0f };

				//octave 1, peak mountains, structural land masses(low frequency, high amplitude)
				baseNoise += glm::perlin(glm::vec2(WorldX * 0.02f, WorldZ * 0.02f)) * 1.0f;

				//octave 2, mild landmasses(mild frequency, mild amplitude)
				baseNoise += glm::perlin(glm::vec2(WorldX * 0.04f, WorldZ * 0.04f)) * 0.5f;

				//octave 3, low grounds(high frequency, low amplitude)
				baseNoise += glm::perlin(glm::vec2(WorldX * 0.12f, WorldZ * 0.12f)) * 0.25f;

				//normalize base noise to [0, 1];
				baseNoise = (baseNoise + 1.0f) / 2.0f;
				
				float mountainShape{ std::powf(baseNoise, 3.0f) };

				float finalHeightOffset{ 0.0f };

				if (continentNorm > 0.7f) {
					finalHeightOffset = mountainShape * 200.0f;
				}
				else if (continentNorm > 0.4f) {
					float blend{ (continentNorm - 0.4f) / 0.2f }; //lerp factor
					float lowLand{ baseNoise * 15.0f };
					float highLand{ mountainShape * 200.0f };
					finalHeightOffset = std::lerp(lowLand, highLand, blend);
				}
				else {
					finalHeightOffset = baseNoise * 15.0f;
				}

				//float tanWave{ glm::tan(WorldX * 0.05f + WorldZ * 0.05f) };
				//tanWave = glm::clamp(tanWave, -5.0f, 5.0f);

				//finalHeightOffset = tanWave * 10.0f;

				int baseHeight{ 60 };
				
				int surfaceHeight{ baseHeight + static_cast<int>(finalHeightOffset) };

				if (surfaceHeight < 1) surfaceHeight = 1;
				else if (surfaceHeight > 255) surfaceHeight = 255;

				for (int y{}; y < HEIGHT; ++y) {
					int index{ GetIndex(x, y, z) };

					if (y > surfaceHeight) {
						m_Blocks.at(index) = BlockType::AIR;
					}
					else if (y == surfaceHeight) {
						m_Blocks.at(index) = BlockType::GRASS;
					}
					else if (y > surfaceHeight - 4) {
						m_Blocks.at(index) = BlockType::DIRT;
					}
					else {
						m_Blocks.at(index) = BlockType::STONE;
					}
				}
			}
		}

	}

	void Chunk::BuildMesh(std::vector<Vertex>& outVertices, std::vector<uint32_t>& outIndices, const ChunkBuildRequest& req) {

		int vertexOffset{};

		for (int x{}; x < WIDTH; ++x) {
			for (int z{}; z < DEPTH; ++z) {
				for (int y{}; y < HEIGHT; ++y) {

					uint8_t blockType{ GetBlock(x, y, z) };

					if (blockType == BlockType::AIR) continue;	

					glm::ivec3 worldBlockPos{ x, y, z };

					for (int face{}; face < 6; ++face) {

						const glm::vec3& faceNormal{ Cube::getVertexNormals().at(face) };

						int nx{ static_cast<int>(faceNormal.x) + x };
						int ny{ static_cast<int>(faceNormal.y) + y };
						int nz{ static_cast<int>(faceNormal.z) + z };

						if (ny < 0) continue;

						if (GetBlockWithNeighCheck(nx, ny, nz, req) == BlockType::AIR) {

							int texLayerId{};

							if (blockType == BlockType::GRASS) {
								texLayerId = (face == static_cast<int>(Cube::Face::TOP)) ? 0 : 1;
								if (face == static_cast<int>(Cube::Face::BOTTOM)) texLayerId = 2;
							}
							else if (blockType == BlockType::DIRT) {
								texLayerId = 2;
							}
							else if (blockType == BlockType::STONE) {
								texLayerId = 3;
							}
							else texLayerId = 3;

							PushFaceVertex(static_cast<Cube::Face>(face), outVertices, outIndices, worldBlockPos,
								vertexOffset, texLayerId);
						}
					}
				}
			}
		}
	}

	void Chunk::UploadVertexDataToGpu(std::vector<Vertex>& vertices, std::vector<uint32_t>& indices) {

		if (vertices.empty() || indices.empty()) return;

		if (!m_Vao) {
			m_Vao = std::make_unique<VertexArray>();
			m_Vbo = std::make_unique<VertexBuffer>(sizeof(Vertex) * vertices.size(), &vertices[0].data);
			m_Ebo = std::make_unique<ElementBuffer>(indices.size(), indices.data());
			m_Vbl = std::make_unique<VertexBufferLayout>();
			m_Vbl->PushBack<uint32_t>(1); //vertex position
			//m_Vbl->PushBack<float>(1); //vertex faceID
			//m_Vbl->PushBack<uint32_t>(1); //vertex uvw coords(texCoords)
			m_Vao->AddBuffer(*(m_Vbo), *(m_Vbl));
			m_Ebo->Bind();
		}
		else {
			m_Vao->Bind();
			m_Vbo->UpdateData(sizeof(Vertex) * vertices.size(), &vertices[0].data);
			m_Ebo->UpdateData(indices.size(), indices.data());
		}

	}

	void Chunk::RenderChunk() {
	
		if(m_Vao) Renderer::DrawElements(*(m_Vao), *(m_Ebo));

	}

	//helper function definitions

	BlockType Chunk::GetBlockWithNeighCheck(int x, int y, int z, const ChunkBuildRequest& req) {
	
		if (x >= 0 && x < WIDTH && z >= 0 && z < DEPTH && y >= 0 && y < HEIGHT) {
			return m_Blocks.at(y + (z * HEIGHT) + (x * HEIGHT * DEPTH));
		}

		if (y < 0 || y >= HEIGHT) return BlockType::AIR;

		if (x == WIDTH && req.eastBorder.hasData) {
			if (z >= 0 && z < DEPTH) {
				return req.eastBorder.blocks.at(y + (z * HEIGHT));
			}
			return BlockType::AIR;
		}

		if (x == -1 && req.westBorder.hasData) {
			if (z >= 0 && z < DEPTH) {
				return req.westBorder.blocks.at(y + (z * HEIGHT));
			}
			return BlockType::AIR;
		}

		if (z == DEPTH && req.northBorder.hasData) {
			if (x >= 0 && x < WIDTH) {
				return req.northBorder.blocks.at(y + (x * HEIGHT));
			}
			return BlockType::AIR;
		}

		if (z == -1 && req.southBorder.hasData) {
			if (x >= 0 && x < WIDTH) {
				return req.southBorder.blocks.at(y + (x * HEIGHT));
			}
			return BlockType::AIR;
		}

		return BlockType::AIR;
	}

	void Chunk::PushFaceVertex(Cube::Face face, std::vector<Vertex>& outVertices, std::vector<uint32_t>& outIndices, const glm::ivec3& worldBlockPos,
			 int& indexOffset, int texLayerID) {

		//vertex position
		int x{ worldBlockPos.x };
		int y{ worldBlockPos.y };
		int z{ worldBlockPos.z };

		//block face ID
		int faceID{ static_cast<int>(face) };

		//vertex posiiton
		for (int i{}; i < 4; ++i) {

			Vertex vertex{};

			const glm::vec2& faceUVcoords{ Cube::getFaceUVCoords(face, i) };
			int u{ static_cast<int>(faceUVcoords.x) };
			int v{ static_cast<int>(faceUVcoords.y) };

			uint32_t packedData{ PackVertexData(x, y, z, u, v, texLayerID, faceID) };

			vertex.data = packedData;

			outVertices.push_back(vertex);
		}

		for (int i{}; i < 6; ++i) {
			outIndices.push_back(Cube::getIndices().at(i) + indexOffset);
		}

		indexOffset += 4;

	}

}