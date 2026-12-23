#include "ServerActionManager.h"
#include "../LogMessages/ServerLogMessages.h"
#include "../Actions/Implementations/MovePlayerAction.h"
#include <Networking/Packets/Impementations/MovePlayerPacket.h>
#include <Networking/Packets/PacketTypes.h>

ServerActionManager& ServerActionManager::GetInstance()
{
	static ServerActionManager oServerActionManager;
	return oServerActionManager;
}

bool ServerActionManager::Sumbit(const IN networking::ReceivedPacket& oRecievedPacket)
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

	if (!Enqueue(std::move(oAction)))
		return false;

	return true;
}

common::Scope<ServerAction> ServerActionManager::ConstructAction(const IN networking::ReceivedPacket& oRecievedPacket)
{
	const auto pPacket = m_oPacketFactory.ConstructPacket(oRecievedPacket);
	if (!pPacket)
	{
		LOG_DEBUG(SERVER_LOG_PACKET_CONSTRUCT_FAILED,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId, oRecievedPacket.oSocketAddress.ToString());

		return nullptr;
	}

	switch (pPacket->oPacketHeader.ePacketType)
	{
	case networking::PacketTypes::MovePlayer:
	{
		auto pMovePlayerPacket = dynamic_cast<const networking::MovePlayerPacket*>(pPacket.get());

		if (!pMovePlayerPacket)
			return nullptr;

		return common::CreateScope<MovePlayerAction>(pMovePlayerPacket->nSessionId,
			pMovePlayerPacket->fMovePositionX, pMovePlayerPacket->fMovePositionY, pMovePlayerPacket->dDeltaTime);
	}

	default:
		LOG_WARN(SERVER_LOG_NO_ACTION_FOR_PACKET,
			networking::GetPacketName(oRecievedPacket.ePacketType),
			oRecievedPacket.nRequestId, oRecievedPacket.oSocketAddress.ToString());

		return nullptr;
	}
}