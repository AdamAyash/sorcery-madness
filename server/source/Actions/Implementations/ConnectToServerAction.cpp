#include "ConnectToServerAction.h"
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>
#include "../../LogMessages/ServerLogMessages.h"

ConnectToServerAction::ConnectToServerAction(const IN networking::SocketAddress& oClientAddress)
	: ServerAction(oClientAddress)
{
}

ConnectToServerAction::~ConnectToServerAction()
{
}

bool ConnectToServerAction::Execute(IN ServerContext& oServerContext)
{
	const auto oClientSession = oServerContext.oSessionManager->CreateSession(m_oClientAddress);
	if (!oClientSession.has_value())
		return false;

	networking::ConnectionAcceptedPacket oConnectionAcceptedPacket;
	oConnectionAcceptedPacket.nSessionId = oClientSession.value();

	if (!oServerContext.oNetworkManager.SendPacket(oConnectionAcceptedPacket, &m_oClientAddress))
	{
		LOG_ERROR(SERVER_LOG_CONNECTION_ACCEPTED_SEND_FAILED, oClientSession.value(), m_oClientAddress.ToString());
		return false;
	}

	gameShared::Player oPlayer;
	oPlayer.nSessionId = oClientSession.value();
	oPlayer.fPositionX = 500;
	oPlayer.fPositionY = 500;

	oServerContext.oServerWorld->m_oPlayers.push_back(oPlayer);

	LOG_INFO(SERVER_LOG_CLIENT_CONNECTED, oClientSession.value(), m_oClientAddress.ToString());

	return true;
}

ActionCategory ConnectToServerAction::GetActionCategory() const
{
	return ActionCategory::System;
}