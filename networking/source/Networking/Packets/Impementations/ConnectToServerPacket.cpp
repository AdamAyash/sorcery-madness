#include "ConnectToServerPacket.h"

namespace networking
{
	ConnectToServerPacket::ConnectToServerPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::ConnectToServer;
	}
}