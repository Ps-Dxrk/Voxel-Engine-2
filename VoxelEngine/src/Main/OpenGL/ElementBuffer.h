#pragma once

#include "glad/glad.h"

namespace Dark {

	class ElementBuffer
	{

	private:

		uint32_t m_RendererID{};

		uint32_t m_Count{};

	public:
		ElementBuffer(uint32_t count, const void* data);
		~ElementBuffer();

		inline void Bind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID); }
		inline void UnBind() const { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); }

		void UpdateData(uint32_t count, const void* data);

		inline uint32_t GetCount() const { return m_Count; }

	};

}