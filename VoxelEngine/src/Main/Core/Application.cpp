#include "pch.h"
#include "Application.h"

#include "Renderer.h"

#include "Window.h"

#include "Game.h"

#include "Log.h"

//IMGUI
#include "ImGui/imgui.h"
#include "ImGui/imgui_impl_glfw.h"
#include "ImGui/imgui_impl_opengl3.h"

namespace Dark {

	Application::Application() {

		//logging
		Log::Init();
		CORE_LOG_INFO("[MAIN] Application Initialized!");

		//window
		m_Window = Dark::Window::InitWindow("Voxel Engine", 960, 540, true, 75);

		//IMGUI stuff
		ImGui::CreateContext();
		ImGui::StyleColorsDark();
		ImGui_ImplGlfw_InitForOpenGL(const_cast<GLFWwindow*>(m_Window->GetWindowPtr()), true);
		ImGui_ImplOpenGL3_Init("#version 330");

		//Renderer Init
		Renderer::Init(m_Window);

		//Game object
		m_Game = std::make_unique<Game>(m_Window);

		//App Loop and stuff
		m_lastTime = m_Window->GetCurTime() * 1000.0f;
		m_Accumulator = 0.0f;
		m_UPS = 60;
		m_updateTime = 1000.0f / m_UPS;
	}

	Application::~Application() {

		CORE_LOG_WARN("[MAIN] DeInitializing Application!");

		//destroying window
		Dark::Window::DestroyWindow(m_Window);

		CORE_LOG_INFO("[MAIN] Application DeInitialized!");

	}

	void Application::Run() {

		while (!m_AppClosed) {
			//checking if the window is closed or not
			m_AppClosed = m_Window->CheckClose();

			//stuff
			m_curTime = m_Window->GetCurTime() * 1000.0f;
			m_deltaTime = m_curTime - m_lastTime;
			m_lastTime = m_curTime;

			if (m_deltaTime > 250.0f) m_deltaTime = 250.0f;
			m_Accumulator += m_deltaTime;

			while (m_Accumulator >= m_updateTime) {

				//update stuff
				m_Game->OnUpdate();

				//reducing the deltaupdate
				m_Accumulator -= m_updateTime;
			}

			//imgui updates and stuff
			OnImGUI();


			//render
			ImGui::Render(); //ImGUI render

			Renderer::Clear({ 0.529411f, 0.80784f, 0.92156f, 1.0f });

			//render stuff
			m_Game->OnRender();

			/*ImGUI opengl render*/
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData()); //imgui render opengl

			//swapping buffers
			m_Window->WinEvents();
		}

	}

	void Application::OnImGUI() {
		//New IMGUI frame
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		//Rendering
		ImGui::Begin("Menu");

		m_Game->OnImGui();

		ImGui::End();
		//END

	}

}