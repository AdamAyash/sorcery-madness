#include "ServerNetworkManager.h"
#include "../LogMessages/ServerLogMessages.h"
#include <Networking/Packets/PacketDetails.h>
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>
#include "../Sessions/SessionManager.h"
#include "../Actions/Implementations/CreatePlayerAction.h"
#include "../Actions/Implementations/RemovePlayerAction.h"

ServerNetworkManager::ServerNetworkManager(IN SessionManager& oSessionManager,
	IN const std::string& strServerIpAddress, IN const std::string& strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
	, m_oSessionManager(oSessionManager)
{
}

ServerNetworkManager::~ServerNetworkManager()
{
}

bool ServerNetworkManager::Start()
{
	common::Logger::Init("Server");

	if (!BASE::Start())
	{
		LOG_ERROR(SERVER_LOG_NETWORK_START_FAILED);
		return false;
	}

	LOG_INFO(SERVER_LOG_STARTING);

	m_oSocket = common::CreateScope<networking::ServerSocket>(m_strIpAddress, m_strPort);
	if (!m_oSocket->Open())
	{
		LOG_ERROR(SERVER_LOG_SOCKET_OPEN_FAILED, m_strIpAddress, m_strPort);
		return false;
	}

	LOG_INFO(SERVER_LOG_STARTED, m_strIpAddress, m_strPort);

	return true;
}

void ServerNetworkManager::Update()
{
	ReceivePackets();
	ProcessPendingPackets();
	ProcessPackets();
}

bool ServerNetworkManager::ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket)
{
	const networking::PacketDetails oPacketDetails = networking::GetPacketDetails(oReceivedPacket.ePacketType);
	if (oPacketDetails.ePacketCategory == networking::PacketCategory::System)
	{
		if (!ProcessSystemPackets(oReceivedPacket))
			return false;
	}
	else if (oPacketDetails.ePacketCategory == networking::PacketCategory::Game)
	{
		if(!ProcessGamePackets(oReceivedPacket))
			return false;
	}
	else 
	{
		//TODO LOG
		return false;
	}

	return true;
}

bool ServerNetworkManager::ProcessSystemPackets(const IN networking::ReceivedPacket& oReceivedPacket)
{
	switch (oReceivedPacket.ePacketType)
	{
	case networking::PacketTypes::Connect:
	{
		const auto oSessionId = m_oSessionManager.CreateSession(oReceivedPacket.oSocketAddress);
		if (!oSessionId.has_value())
		{
			//TODO REJECT PACKET.. or disconnect
			return false;
		}

		networking::ConnectionAcceptedPacket oConnectionAcceptedPacket;
		oConnectionAcceptedPacket.nSessionId = oSessionId.value();

		if (!SendPacket(oConnectionAcceptedPacket, &oReceivedPacket.oSocketAddress))
		{
			//TODO LOG
			return false;
		}

		m_oServerActionManager.Enqueue(common::CreateScope<CreatePlayerAction>(oSessionId.value()));
		break;
	}

	case networking::PacketTypes::Disconnect:
	{
		const auto oSessionId = m_oSessionManager.FindByAddress(oReceivedPacket.oSocketAddress);
		if (!oSessionId.has_value())
		{
			//TODO REJECT PACKET.. or disconnect
			return false;
		}

		if (!m_oSessionManager.RemoveSession(oSessionId.value()))
		{
			//TODO LOG
			return false;
		}

		m_oServerActionManager.Enqueue(common::CreateScope<RemovePlayerAction>(oSessionId.value()));

		LOG_INFO("Client has disconnected from the server: {0}", oReceivedPacket.oSocketAddress.ToString());

		break;
	}
	}
	return true;
}

bool ServerNetworkManager::ProcessGamePackets(const IN networking::ReceivedPacket& oReceivedPacket)
{
	if (!m_oServerActionManager.Sumbit(oReceivedPacket))
	{
		//TODO LOG
		return false;
	}

	return true;
}
