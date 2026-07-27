#pragma once

namespace Dark {

	class Window;
	class Camera;
	class World;

	class Game
	{
	private:

		const Window* m_WindowRef;

		//camera
		std::unique_ptr<Camera> m_Camera;

		//world
		std::unique_ptr<World> m_World;

	public:
		Game(const Window* winRef);
		~Game();

		void OnUpdate();
		void OnRender();

		void OnImGui();

	private:

	};

}
