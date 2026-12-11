#include "PacketFactory.h"
#include "Impementations/ConnectToServerPacket.h"
#include "Impementations/ConnectionAcceptedPacket.h"

namespace networking
{
	common::Scope<Packet> PacketFactory::ConstructPacket(const IN ReceivedPacket& oRecievedPacket)
	{
		switch (oRecievedPacket.ePacketType)
		{
		case PacketTypes::ConnectToServer:
			return Deserialize<ConnectToServerPacket>(oRecievedPacket.oPacketPayload);
		case PacketTypes::ConnectionAccepted:
			return Deserialize<ConnectionAcceptedPacket>(oRecievedPacket.oPacketPayload);

		default:
			return nullptr;
		}
	}

}