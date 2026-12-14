#include "ConnectToServerPacket.h"

namespace networking
{
	ConnectToServerPacket::ConnectToServerPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::ConnectToServer;
		oPacketHeader.ePacketSendStrategy = PacketSendStrategy::Reliable;
		oPacketHeader.eRetryPolicy = PacketRetryPolicy::Unlimited;
	}
}