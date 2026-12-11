#pragma once

#include <Common/Common.h>

namespace gameShared
{
	class Player final
	{
	public:
		Player();
		~Player();

	public:
		uint32_t nSessionId = 0;
		float fPositionX =  0.0f;
		float fPositionY = 0.0f;
	};
}
