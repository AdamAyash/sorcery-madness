#pragma once

#include <Common/Common.h>
#include "PacketHeader.h"
#include "../NetworkingConfig.h"
#include "../Socket/SocketAddress.h"

namespace networking
{
	struct ReceivedPacket
	{
		ReceivedPacket()
		{
		}

		uint32_t nRequestId = 0;
		SocketAddress oSocketAddress;
		PacketTypes ePacketType = PacketTypes::Undefined;
		int nPacketSize = 0;
		std::vector<uint8_t> oPacketPayload{};
	};

	using ReceivedPacketsList = std::vector<ReceivedPacket>;
}