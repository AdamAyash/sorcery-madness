#include "ClientActionManager.h"
#include "../Implementations/ConnectionAcceptedAction.h"
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>
#include "../../../LogMessages/ClientLogMessages.h"
#include <Networking/Packets/Impementations/WorldSimulationPacket.h>
#include "../Implementations/SimulateWorldAction.h"

ClientActionManager& ClientActionManager::GetInstance()
{
	static ClientActionManager oClientActionManager;
	return oClientActionManager;
}


bool ClientActionManager::Submit(const IN networking::ReceivedPacket& oRecievedPacket)
{
	auto oAction = ConstructAction(oRecievedPacket);
	if (!oAction)
	{
		LOG_DEBUG(CLIENT_LOG_PACKET_NOT_QUEUED,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId,
			oRecievedPacket.oSocketAddress.ToString());

		return false;
	}

	m_oActionQueue.push_back(std::move(oAction));
	return true;
}

bool ClientActionManager::Execute(IN GameContext& oGameContext)
{
	for (const auto& oAction : m_oActionQueue)
	{
		if (!oAction->Execute(oGameContext))
		{
			LOG_WARN(CLIENT_LOG_ACTION_FAILED, typeid(*oAction).name());
		}
	}

	m_oActionQueue.clear();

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
			if (!pConnectionAccptedPacket)
				return nullptr;

		return common::CreateScope<ConnectionAccptedAction>(pConnectionAccptedPacket->nSessionId);
	}

	case networking::PacketTypes::WorldSimulation:
	{
		auto pServerSimulationPacket = dynamic_cast<const networking::WorldSimulationPacket*>(pPacket.get());
		if (!pServerSimulationPacket)
			return nullptr;

		return common::CreateScope<SimulateWorldAction>(pServerSimulationPacket->oPlayers);
	}

	default:
		LOG_WARN(CLIENT_LOG_NO_ACTION_FOR_PACKET,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId);

		return nullptr;
	}
}