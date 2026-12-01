#pragma once

#include <Common/Common.h>
#include "PacketTypes.h"
#include "PacketRetryPolicy.h"
#include "PacketSendStrategy.h"

namespace networking
{
	struct PacketHeader
	{
		PacketHeader()
		{
		}

		__int64 nnRequestId = 0;
		PacketRetryPolicy eRetryPolicy = PacketRetryPolicy::Limited;
		PacketSendStrategy ePacketSendStrategy = PacketSendStrategy::Unreliable;
		PacketTypes ePacketType = PacketTypes::Undefined;
	};
}
