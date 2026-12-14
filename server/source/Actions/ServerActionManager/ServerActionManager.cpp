#include "ServerActionManager.h"
#include "../Implementations/ConnectToServerAction.h"
#include "../../LogMessages/ServerLogMessages.h"
#include <typeinfo>

ServerActionManager::ServerActionManager()
{
}

ServerActionManager& ServerActionManager::GetInstance()
{
	static ServerActionManager oServerActionManager;
	return oServerActionManager;
}

bool ServerActionManager::Submit(const IN networking::ReceivedPacket& oRecievedPacket)
{
	auto oAction = ConstructAction(oRecievedPacket);
	if (!oAction)
	{
		LOG_DEBUG(SERVER_LOG_PACKET_NOT_QUEUED,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId,
			oRecievedPacket.oSocketAddress.ToString());

		return false;
	}

	m_oActionQueue.push_back(std::move(oAction));

	return true;
}

bool ServerActionManager::Execute(IN ServerContext& oServerContext, OPTIONAL ActionCategory eActionCatergory)
{
	for (const auto& oAction : m_oActionQueue)
	{
		if (eActionCatergory != oAction->GetActionCategory())
			continue;

		if (!oAction->Execute(oServerContext))
		{
			LOG_WARN(SERVER_LOG_ACTION_FAILED, typeid(*oAction).name());
		}
	}

	m_oActionQueue.clear();

	return true;
}

common::Scope<ServerAction> ServerActionManager::ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket)
{
	const auto pPacket =  m_oPacketFactory.ConstructPacket(oRecievedPacket);
	if (!pPacket)
	{
		LOG_DEBUG(SERVER_LOG_PACKET_CONSTRUCT_FAILED,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId,
			oRecievedPacket.oSocketAddress.ToString());

		return nullptr;
	}

	switch (pPacket->oPacketHeader.ePacketType)
	{
	case networking::PacketTypes::ConnectToServer:
		return common::CreateScope<ConnectToServerAction>(oRecievedPacket.oSocketAddress);

		default:
			LOG_WARN(SERVER_LOG_NO_ACTION_FOR_PACKET,
				networking::GetPacketName(oRecievedPacket.ePacketType),
				oRecievedPacket.nRequestId,
				oRecievedPacket.oSocketAddress.ToString());

			return nullptr;
	}
}