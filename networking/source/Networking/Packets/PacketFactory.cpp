#include "PacketFactory.h"
#include "Impementations/ConnectToServerPacket.h"
#include "Impementations/ConnectionAcceptedPacket.h"
#include "Impementations/WorldSimulationPacket.h"

namespace networking
{
	common::Scope<Packet> PacketFactory::ConstructPacket(const IN ReceivedPacket& oRecievedPacket)
	{
		common::Scope<Packet> pPacket = nullptr;

		switch (oRecievedPacket.ePacketType)
		{
		case PacketTypes::ConnectToServer:
			pPacket = Deserialize<ConnectToServerPacket>(oRecievedPacket.oPacketPayload);
			break;
		case PacketTypes::ConnectionAccepted:
			pPacket = Deserialize<ConnectionAcceptedPacket>(oRecievedPacket.oPacketPayload);
			break;
		case PacketTypes::WorldSimulation:
			pPacket = Deserialize<WorldSimulationPacket>(oRecievedPacket.oPacketPayload);
			break;

		default:
			LOG_WARN(NET_LOG_PACKET_UNKNOWN_TYPE,
				static_cast<uint16_t>(oRecievedPacket.ePacketType),
				oRecievedPacket.nRequestId,
				oRecievedPacket.oSocketAddress.ToString());

			return nullptr;
		}

		if (!pPacket)
		{
			LOG_WARN(NET_LOG_PACKET_DESERIALIZE_FAILED,
				GetPacketName(oRecievedPacket.ePacketType),
				oRecievedPacket.nRequestId,
				oRecievedPacket.oSocketAddress.ToString());
		}

		return pPacket;
	}

}