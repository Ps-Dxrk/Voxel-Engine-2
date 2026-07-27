#include "pch.h"
#include "ElementBuffer.h"

namespace Dark {

	ElementBuffer::ElementBuffer(uint32_t count, const void* data)
		: m_Count(count) {

		glGenBuffers(1, &m_RendererID);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * count, data, GL_STATIC_DRAW);

	}

	ElementBuffer::~ElementBuffer() {
		glDeleteBuffers(1, &m_RendererID);
	}

	void ElementBuffer::UpdateData(uint32_t count, const void* data) {
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_RendererID);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * count, data, GL_STATIC_DRAW);
	}


}