#pragma once

#include "Packet.h"
#include <chrono>
#include <vector>
#include "../NetworkingConfig.h"
#include "../Socket/SocketAddress.h"

namespace networking
{
	struct PendingPacket
	{
		PendingPacket()
		{
			nPacketRetryTimeoutInSeconds = n_MAX_PACKET_RETRY_TIMEOUT_IN_SECONDS;
		}

		uint32_t nRequestId = 0;
		PacketTypes ePacketType = PacketTypes::Undefined;
		PacketRetryPolicy eRetryPolicy = PacketRetryPolicy::Limited;
		short sRetryCount = 0;
		std::vector<uint8_t> oPacketSerializedData;
		int nPacketRetryTimeoutInSeconds = 0;
		SocketAddress oDestinationAddress;
		std::chrono::steady_clock::time_point oLastSentTimeStamp;
	};
}