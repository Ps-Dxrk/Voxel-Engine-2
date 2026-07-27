#pragma once

namespace Dark {

	//forward decl of shit
	class Window;
	class Game;
	/**********/

	class Application
	{

	private:

		bool m_AppClosed{};

		//window
		Window* m_Window;
		
		//game obj
		std::unique_ptr<Game> m_Game;


		//App Loop and time stuff
		double m_curTime{}, m_lastTime{};
		double m_updateTime{};
		double m_deltaTime{};
		uint64_t m_UPS{};
		double m_Accumulator{};

	public:
		Application();
		~Application();

		void Run();

		void OnImGUI();

	};

}