#include "pch.h"
#include "InputEvent.h"

#include "GLFW/glfw3.h"

namespace Dark {


	void Input::SetKeyPress(int key, bool val) {

		Input::s_keys[key] = val;

	}

	bool Input::GetKeyPress(int key) {

		return Input::s_keys[key];

	}

	void Input::SetMouseCurPos(float x, float y) {
		Input::s_MouseX = x;
		Input::s_MouseY = y;
	}

	float Input::GetMouseCurPosX() { return Input::s_MouseX; }
	float Input::GetMouseCurPosY() { return Input::s_MouseY; }

}