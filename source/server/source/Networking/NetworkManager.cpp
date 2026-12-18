#include "NetworkManager.h"
#include "../LogMessages/ServerLogMessages.h"
#include <Networking/Packets/PacketDetails.h>
#include <Networking/Packets/Impementations/ConnectionAcceptedPacket.h>
#include "../Sessions/SessionManager.h"

NetworkManager::NetworkManager(SessionManager& oSessionManager,
	const std::string& strServerIpAddress, const std::string& strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
	, m_oSessionManager(oSessionManager)
{
}

NetworkManager::~NetworkManager()
{
}

bool NetworkManager::Start()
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

void NetworkManager::Update()
{
	ReceivePackets();
	ProcessPendingPackets();
	ProcessPackets();
}

bool NetworkManager::ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket)
{
	const networking::PacketDetails oPacketDetails = networking::GetPacketDetails(oReceivedPacket.ePacketType);
	if (oPacketDetails.ePacketCategory == networking::PacketCategory::Connection)
	{
		if (!HandleConnections(oReceivedPacket))
		{
			//TODO LOG
			return false;
		}
	}

	return true;
}

bool NetworkManager::HandleConnections(const IN networking::ReceivedPacket& oReceivedPacket)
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

			//m_oServerContext.oServerWorld->AddPlayer(oSessionId.value());

			break;
		}
	}

	return true;
}