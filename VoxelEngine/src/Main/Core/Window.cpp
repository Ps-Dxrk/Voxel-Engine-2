#include "pch.h"
#include "Window.h"

#include "glad/glad.h"

#include "GLFW/glfw3.h"

#include "EventSys/InputEvent.h"

#include "Log.h"

namespace Dark {

	static void winResizeCallBack(GLFWwindow* win, int Width, int Height) {

		glViewport(0, 0, Width, Height);

	}

	static void winKeyCallBack(GLFWwindow* win, int key, int scancode, int action, int mod) {

		if (action == GLFW_PRESS) {
			Dark::Input::SetKeyPress(key, true);
		}
		else if (action == GLFW_RELEASE) {
			Dark::Input::SetKeyPress(key, false);
		}

	}

	static void winMouseCurPosCallBack(GLFWwindow* win, double xPos, double yPos) {

		Input::SetMouseCurPos(static_cast<float>(xPos), static_cast<float>(yPos));

	}

	Window::Window(const std::string& title, int _w, int _h, bool _resize, int _fps)
		: m_Width(_w), m_Height(_h), m_Fps(_fps) {

		std::stringstream ss;
		ss << "[MAIN] GLFW Version: " << glfwGetVersionString();
		CORE_LOG_WARN(ss.str());

		CORE_LOG_WARN("[MAIN] Initializing Window!");

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		glfwWindowHint(GLFW_RESIZABLE, _resize ? GL_TRUE : GL_FALSE);
		m_Window = glfwCreateWindow(m_Width, m_Height, title.c_str(), nullptr, nullptr);

		if (m_Window) {
			CORE_LOG_WARN("[MAIN] Creating OpenGL Context!");
			glfwMakeContextCurrent(m_Window);
			CORE_LOG_INFO("[MAIN] OpenGl Context Version: 4.4");
		}

		if (m_Window) {
			CORE_LOG_INFO("[MAIN] Glad Initialized!");
			gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		}

		glViewport(0, 0, m_Width, m_Height);

		//gl state functions
		glEnable(GL_DEPTH_TEST);

		//backface culling
		glEnable(GL_CULL_FACE);
		glCullFace(GL_BACK);
		glFrontFace(GL_CCW);

		CORE_LOG_INFO("[MAIN] Back Face Culling Enabled!");
	}
	Window::~Window() {
		CORE_LOG_WARN("[MAIN] Destroying Window!");

		glfwDestroyWindow(m_Window);

		CORE_LOG_WARN("[MAIN] Destroyed Window!");

		CORE_LOG_WARN("[MAIN] Deinitializing Glfw Library!");
		glfwTerminate();
		CORE_LOG_INFO("[MAIN] Deinitialized Glfw Library!");
	}

	bool Window::CheckClose() const{
		return glfwWindowShouldClose(m_Window);
	}

	void Window::WinEvents() const{

		if (Input::GetKeyPress(GLFW_KEY_LEFT_ALT)) glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
		else if (Input::GetKeyPress(GLFW_KEY_RIGHT_ALT)) glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

		glfwSwapBuffers(m_Window);
		glfwPollEvents();
	}

	void Window::WaitExec(double _Tms) { glfwWaitEventsTimeout(_Tms); }

	double Window::GetCurTime() const{ return glfwGetTime(); }

	int Window::GetFps() const{ return m_Fps; }

	Window* Window::InitWindow(const std::string& title, int _w, int _h, bool _resize, int _fps) {

		if (!glfwInit()) {
			CORE_LOG_ERROR("[MAIN] Couldn't Initialize Glfw Library!");
			return nullptr;
		}

		CORE_LOG_INFO("[MAIN] Initialized GLFW library!");

		Window* win{ new Window(title, _w, _h, _resize, _fps) };

		if (!win || !win->GetWindowPtr()) {
			CORE_LOG_ERROR("[MAIN] Failed To Create Window!");
			return nullptr;
		}
		CORE_LOG_INFO("[MAIN] Window Initiazlied!");

		glfwSetKeyCallback(const_cast<GLFWwindow*>(win->GetWindowPtr()), winKeyCallBack);
		CORE_LOG_INFO("[MAIN] Window Input Event: Key CallBack Set Successfully!");

		glfwSetCursorPosCallback(const_cast<GLFWwindow*>(win->GetWindowPtr()), winMouseCurPosCallBack);
		CORE_LOG_INFO("[MAIN] Window Input Event: CursorPos CallBack Set Successfully!");

		glfwSetWindowSizeCallback(const_cast<GLFWwindow*>(win->GetWindowPtr()), winResizeCallBack);
		CORE_LOG_INFO("[MAIN] Window Input Event: Window Size CallBack Set Successfully!");

		glfwSwapInterval(0);
		CORE_LOG_INFO("[MAIN] Window VSYNC: OFF");

		return win;

	}

	void Window::DestroyWindow(Window*& win) {
		if (win) {
			delete win;
			win = nullptr;
		}

		return;
	}
}