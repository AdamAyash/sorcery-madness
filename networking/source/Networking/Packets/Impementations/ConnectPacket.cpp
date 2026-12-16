#include "ConnectPacket.h"

namespace networking
{
	ConnectPacket::ConnectPacket()
	{
		oPacketHeader.ePacketType = PacketTypes::Connect;
	}
}