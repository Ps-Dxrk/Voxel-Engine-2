#include "pch.h"
#include "Log.h"

namespace Dark {

	void Log::Init() {

		spdlog::set_pattern("%^[%d-%m-%Y][%T] [Logger:%n]: %v%$");

		s_CoreLogger = spdlog::stdout_color_mt("Core Logger");
		s_CoreLogger->set_level(spdlog::level::trace);

		CORE_LOG_INFO("[MAIN] LOG Initialized!");

	}

}