#include "ConnectToServerAction.h"
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>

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
		//TODO LOG
		return false;
	}

	gameShared::Player oPlayer;
	oPlayer.nSessionId = oClientSession.value();

	oServerContext.oServerWorld->m_oPlayers.push_back(oPlayer);

	return true;
}