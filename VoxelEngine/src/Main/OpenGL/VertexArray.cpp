#include "pch.h"
#include "VertexArray.h"

namespace Dark {

	VertexArray::VertexArray() {

		glGenVertexArrays(1, &m_RendererID);
		glBindVertexArray(m_RendererID);

	}

	VertexArray::~VertexArray() {
		glDeleteVertexArrays(1, &m_RendererID);
	}

	void VertexArray::AddBuffer(const VertexBuffer& vb, const VertexBufferLayout& vbl){

		Bind();
		vb.Bind();

		const auto& Elements{ vbl.GetElements() };

		uint32_t offset{};

		for (int i{ 0 }; i < Elements.size(); ++i ) {

			const auto& Element{ Elements.at(i) };

			glEnableVertexAttribArray(i);

			if (Element.type == GL_UNSIGNED_INT || Element.type == GL_INT) {
				glVertexAttribIPointer(i, Element.count, Element.type, vbl.GetStride(), reinterpret_cast<const void*>(static_cast<uintptr_t>(offset)));
			}
			else {
				glVertexAttribPointer(i, Element.count, Element.type, Element.normalized, vbl.GetStride(), reinterpret_cast<const void*>(static_cast<uintptr_t>(offset)));
			}

			offset += Element.count * Element.GetTypeSize(Element.type);
		}


	}

}