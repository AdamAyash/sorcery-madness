#include "ClientActionManager.h"
#include "../Implementations/ConnectionAcceptedAction.h"
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>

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
		//TODO LOG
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
		return nullptr;
	}
}