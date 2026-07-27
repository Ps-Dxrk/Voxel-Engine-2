#include "pch.h"
#include "Game.h"

#include "Window.h"

#include "Log.h"

#include "Main/World/World.h"

#include "Main/World/Camera.h"

#include "GLFW/glfw3.h"

namespace Dark {

	Game::Game(const Window* winRef)
		: m_WindowRef(winRef) {

		CORE_LOG_WARN("[MAIN] Initializing Game!");
		
		//stuff
		//camera
		m_Camera = std::make_unique<Camera>(0.0f, 90.0f, 30.0f, 0.5f, 0.10f);

		//world
		m_World = std::make_unique<World>(16); //12 = renderdistance

		//finish
		CORE_LOG_INFO("[MAIN] Initialized Game!");
	}

	Game::~Game() {

		CORE_LOG_WARN("[MAIN] Deinitializing Game!");

		//stuff

		CORE_LOG_INFO("[MAIN] Deinitialized Game!");

	}

	void Game::OnUpdate() {

		//update stuff

		//Camera stuff
		m_Camera->OnUpdate();

		//world update
		m_World->Update(m_Camera);

	}

	void Game::OnRender() {

		//render stuff

		//World Render
		m_World->Render(m_Camera);

	}

	void Game::OnImGui() {

		m_World->OnImGui();

	}
}