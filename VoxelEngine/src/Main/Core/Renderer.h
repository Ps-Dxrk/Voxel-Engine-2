#pragma once

struct Color {
	float r, g, b, a;
};

namespace Dark {

	//forward declaration of stuff
	class VertexArray;
	class ElementBuffer;
	class Shader;
	class Window;
	/*************/

	class Renderer {

		static inline const Window* s_WinRef{};

	private:

	public:

		static void Init(const Dark::Window* winRef);

		static void Clear(Color color);

		static void DrawElements(const VertexArray& va, const ElementBuffer& eb);
	};

}

