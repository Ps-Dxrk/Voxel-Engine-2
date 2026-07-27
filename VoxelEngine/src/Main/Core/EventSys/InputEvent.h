#pragma once

namespace Dark {

	class Input
	{

	private:

		static inline std::array<bool, 348> s_keys{ false };

		static inline float s_MouseX{}, s_MouseY{};

	public:

		static void SetKeyPress(int key, bool val);
		
		static bool GetKeyPress(int key);

		static void SetMouseCurPos(float x, float y);
		static float GetMouseCurPosX();
		static float GetMouseCurPosY();


	};

}