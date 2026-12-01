#pragma once

#include "Packet.h"

namespace networking
{
	struct AcceptPacket : public Packet
	{
		AcceptPacket()
		{
			ePacketType = PacketTypes::Accept;
		}

		__int64 nnAcceptedPacketkId = 0;
	};
}
