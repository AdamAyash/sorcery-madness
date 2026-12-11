#pragma once

namespace networking
{
	enum class PacketRetryPolicy : uint16_t
	{
		Limited,
		Unlimited
	};
}