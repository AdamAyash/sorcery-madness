
#include "Timer.h"

namespace common
{
	Timer::Timer()
	{
	}

	Timer::~Timer()
	{
	}

	void Timer::Restart()
	{
		m_oStartInterval = std::chrono::steady_clock::now();
	}

	float Timer::Elapsed()
	{
		return std::chrono::duration<float>(std::chrono::steady_clock::now() - m_oStartInterval).count();
	}

	float Timer::ElapsedMilliseconds()
	{
		return std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - m_oStartInterval).count();
	}
}