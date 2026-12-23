#include "PacketFactory.h"
#include "Impementations/ConnectPacket.h"
#include "Impementations/ConnectionAcceptedPacket.h"
#include "Impementations/WorldSimulationPacket.h"
#include "Impementations/MovePlayerPacket.h"

namespace networking
{
	common::Scope<Packet> PacketFactory::ConstructPacket(const IN ReceivedPacket& oRecievedPacket)
	{
		common::Scope<Packet> pPacket = nullptr;

		switch (oRecievedPacket.ePacketType)
		{
		case PacketTypes::Connect:
			pPacket = Deserialize<ConnectPacket>(oRecievedPacket.oPacketPayload);
			break;
		case PacketTypes::ConnectionAccepted:
			pPacket = Deserialize<ConnectionAcceptedPacket>(oRecievedPacket.oPacketPayload);
			break;
		case PacketTypes::WorldSimulation:
			pPacket = Deserialize<WorldSimulationPacket>(oRecievedPacket.oPacketPayload);
			break;
		case PacketTypes::MovePlayer:
			pPacket = Deserialize<MovePlayerPacket>(oRecievedPacket.oPacketPayload);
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