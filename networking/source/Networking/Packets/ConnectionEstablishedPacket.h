#pragma once

#include "Packet.h"

namespace networking
{
	struct ConnectionEstablishedPacket : public Packet
	{
		ConnectionEstablishedPacket()
		{
			ePacketType = PacketTypes::ConnectionEstablished;
			ePacketSendStrategy = PacketSendStrategy::Reliable;
		}

		int nPlayerSessionId = 0;
	};
}