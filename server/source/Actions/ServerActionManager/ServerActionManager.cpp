#include "ServerActionManager.h"
#include "../Implementations/ConnectToServerAction.h"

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
		//TODO LOG
		return false;
	}

	m_oActionQueue.push_back(std::move(oAction));

	return true;
}

bool ServerActionManager::Execute(IN ServerContext& oServerContext)
{
	for (const auto& oAction : m_oActionQueue)
	{
		if (!oAction->Execute(oServerContext))
		{
			//TODO LOG
			return false;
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
		//TODO LOG
		return nullptr;
	}

	switch (pPacket->oPacketHeader.ePacketType)
	{
	case networking::PacketTypes::ConnectToServer:
		return common::CreateScope<ConnectToServerAction>(oRecievedPacket.oSocketAddress);

		default:
			return nullptr;
	}
}