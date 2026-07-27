#pragma once

#include "VertexBuffer.h"
#include "VertexBufferLayout.h"

#include "glad/glad.h"

namespace Dark{

	class VertexArray
	{

	private:

		uint32_t m_RendererID{};

	public:
		VertexArray();
		~VertexArray();

		inline void Bind() const { glBindVertexArray(m_RendererID); }
		inline void UnBind() const { glBindVertexArray(0); }

		void AddBuffer(const VertexBuffer& vb, const VertexBufferLayout& vbl);

	};

}