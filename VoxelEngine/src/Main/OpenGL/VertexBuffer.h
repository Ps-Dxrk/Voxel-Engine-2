#pragma once

#include "glad/glad.h";

namespace Dark {

	class VertexBuffer
	{

	private:

		uint32_t m_RendererID{};

	public:

		VertexBuffer(size_t size, const void* data);
		~VertexBuffer();

		inline void Bind() const { glBindBuffer(GL_ARRAY_BUFFER, m_RendererID); }
		inline void UnBind() const { glBindBuffer(GL_ARRAY_BUFFER, m_RendererID); }

		void UpdateData(size_t size, const void* data);

	};

}

