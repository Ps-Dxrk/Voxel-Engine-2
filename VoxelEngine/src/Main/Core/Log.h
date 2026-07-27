#pragma once

#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"

#define CORE_LOG_ERROR(...) ::Dark::Log::GetCoreLogger()->error(__VA_ARGS__)
#define CORE_LOG_CRITICAL(...) ::Dark::Log::GetCoreLogger()->critical(__VA_ARGS__)
#define CORE_LOG_TRACE(...) ::Dark::Log::GetCoreLogger()->trace(__VA_ARGS__)
#define CORE_LOG_WARN(...) ::Dark::Log::GetCoreLogger()->warn(__VA_ARGS__)
#define CORE_LOG_INFO(...) ::Dark::Log::GetCoreLogger()->info(__VA_ARGS__)

namespace Dark {

	class Log
	{
	private:

		static inline std::shared_ptr<spdlog::logger> s_CoreLogger{};

	public:

		static void Init();

		inline static const std::shared_ptr<spdlog::logger>& GetCoreLogger() { return s_CoreLogger; }

	};

}

