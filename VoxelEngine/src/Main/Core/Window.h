#pragma once

struct GLFWwindow;

namespace Dark {

	class Window
	{

	private:
		GLFWwindow* m_Window{};

		int m_Width{}, m_Height{}, m_Fps{};

	public:
		static Window* InitWindow(const std::string& title, int _w, int _h, bool _resize, int _fps);
		static void DestroyWindow(Window*& win);

		inline int GetWidth() const { return m_Width; }
		inline int GetHeight() const { return m_Height; }

		inline const GLFWwindow* GetWindowPtr() const { return m_Window; }
		
		//Window Events
		bool CheckClose() const;
		void WinEvents() const;
		void WaitExec(double _Tms);

		double GetCurTime() const;
		int GetFps() const;

	private:

		Window(const std::string& title, int _w, int _h, bool _reize, int _fps);
		~Window();
	};

}
