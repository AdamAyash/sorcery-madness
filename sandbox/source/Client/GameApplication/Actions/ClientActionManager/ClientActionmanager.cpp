#include "ClientActionManager.h"
#include "../Implementations/ConnectionAcceptedAction.h"
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>
#include "../../../LogMessages/ClientLogMessages.h"

ClientActionManager& ClientActionManager::GetInstance()
{
	static ClientActionManager oClientActionManager;
	return oClientActionManager;
}


bool ClientActionManager::Submit(const IN networking::ReceivedPacket& oRecievedPacket)
{
	return true;
}

bool ClientActionManager::Execute(IN GameContext& oGameContext)
{
	return true;
}

common::Scope<ClientAction> ClientActionManager::ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket)
{
	const auto pPacket = m_oPacketFactory.ConstructPacket(oRecievedPacket);
	if (!pPacket)
	{
		LOG_DEBUG(CLIENT_LOG_PACKET_CONSTRUCT_FAILED,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId);

		return nullptr;
	}

	switch (pPacket->oPacketHeader.ePacketType)
	{
	case networking::PacketTypes::ConnectionAccepted:
	{
		auto pConnectionAccptedPacket = dynamic_cast<const networking::ConnectionAcceptedPacket*>(pPacket.get());
		return common::CreateScope<ConnectionAccptedAction>(pConnectionAccptedPacket->nSessionId);
	}

	default:
		LOG_WARN(CLIENT_LOG_NO_ACTION_FOR_PACKET,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId);

		return nullptr;
	}
}