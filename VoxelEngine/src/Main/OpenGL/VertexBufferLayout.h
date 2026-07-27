#pragma once

#include <cassert>

#include "glad/glad.h"

namespace Dark {

	struct VertexElement {
		uint32_t type{};
		uint32_t count{};
		uint8_t normalized{};

		static uint32_t GetTypeSize(uint32_t GLtype) {
			switch (GLtype) {

			case GL_FLOAT: return sizeof(float);
			case GL_UNSIGNED_INT: return sizeof(uint32_t);
			case GL_UNSIGNED_BYTE: return sizeof(uint8_t);
			default: return 0;

			}
		}
	};

	class VertexBufferLayout
	{

	private:

		uint32_t m_Stride{};

		std::vector<VertexElement> m_Elements{};

	public:
		VertexBufferLayout();


		inline uint32_t GetStride() const { return m_Stride; }
		inline const std::vector<VertexElement>& GetElements() const { return m_Elements; }
		
		template <typename T>
		void PushBack(uint32_t count) {
			static_assert(false);
		}

		template <>
		void PushBack<float>(uint32_t count) {
			m_Elements.emplace_back(GL_FLOAT, count, GL_FALSE);

			m_Stride += count * VertexElement::GetTypeSize(GL_FLOAT);
		}

		template <>
		void PushBack<uint32_t>(uint32_t count) {
			m_Elements.emplace_back(GL_UNSIGNED_INT, count, GL_FALSE);

			m_Stride += count * VertexElement::GetTypeSize(GL_UNSIGNED_INT);
		}

		template <>
		void PushBack<uint8_t>(uint32_t count) {
			m_Elements.emplace_back(GL_UNSIGNED_BYTE, count, GL_TRUE);

			m_Stride += count * VertexElement::GetTypeSize(GL_UNSIGNED_BYTE);
		}
	};

}

