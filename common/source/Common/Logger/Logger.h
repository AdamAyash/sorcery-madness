#pragma once

#include <memory>
#include <string>
#include <spdlog/spdlog.h>

namespace common
{
	class Logger
	{
	public:
		static void Init(const std::string& strLoggerName);

		inline static const std::shared_ptr<spdlog::logger>& GetLogger()
		{
			return s_oLogger;
		}

	private:
		static std::shared_ptr<spdlog::logger> s_oLogger;
	};
};

// Prefixes a log message with the name of the function that logs it: "[Class::Method] Message".
// The message must be a string literal: MSVC defines __FUNCTION__ as a string literal and the two
// are joined at compile time, so spdlog still checks the format string against the arguments.
// Used by the *LogMessages.h files of each project; __FUNCTION__ expands where the message is logged.
#define LOG_WITH_FUNCTION(strMessage) "[" __FUNCTION__ "] " strMessage

//Log macros
#define LOG_INFO(...)	::common::Logger::GetLogger()->info(__VA_ARGS__)
#define LOG_WARN(...)	::common::Logger::GetLogger()->warn(__VA_ARGS__)
#define LOG_TRACE(...)	::common::Logger::GetLogger()->trace(__VA_ARGS__)
#define LOG_ERROR(...)	::common::Logger::GetLogger()->error(__VA_ARGS__)

// Logs an error only the first time this line is reached. For checks inside per-frame loops.
#define LOG_ERROR_ONCE(...)															\
	do																				\
	{																				\
		static bool s_bIsAlreadyLogged = false;										\
		if (!s_bIsAlreadyLogged)													\
		{																			\
			s_bIsAlreadyLogged = true;												\
			LOG_ERROR(__VA_ARGS__);													\
		}																			\
	} while (false)

#ifdef DEBUG
	#define  LOG_DEBUG(...)	::common::Logger::GetLogger()->debug(__VA_ARGS__)
#else
	#define  LOG_DEBUG(...)
#endif
