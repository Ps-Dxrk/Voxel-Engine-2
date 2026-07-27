#include "pch.h"

#include "Core/Application.h"

int main() {

	std::unique_ptr<Dark::Application> app{ std::make_unique<Dark::Application>() };
	app->Run();

	return 0;
}