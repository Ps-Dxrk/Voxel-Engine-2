#include "pch.h"
#include "Renderer.h"

#include "glad/glad.h"

#include "Main/OpenGL/VertexArray.h"
#include "Main/OpenGL/Shader/Shader.h"
#include "Main/OpenGL/VertexBuffer.h"
#include "Main/OpenGL/ElementBuffer.h"

#include "Window.h"

#include "Log.h"

namespace Dark {

	void Renderer::Init(const Dark::Window* winRef) {
		CORE_LOG_WARN("[MAIN] Initializing Renderer!");

		s_WinRef = winRef;

		CORE_LOG_INFO("[MAIN] Initialized Renderer!");
	}

	void Renderer::Clear(Color color) {
		glClearColor(color.r, color.g, color.b, color.a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Renderer::DrawElements(const VertexArray& va, const ElementBuffer& eb) {
		va.Bind();
		eb.Bind();

		glDrawElements(GL_TRIANGLES, eb.GetCount(), GL_UNSIGNED_INT, nullptr);
	}

}