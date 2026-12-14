#include "NetworkClient.h"
#include <Common/Common.h>
#include <Networking/Packets/Impementations/ConnectToServerPacket.h>
#include "../LogMessages/ClientLogMessages.h"
#include "../GameApplication/Actions/ClientActionManager/ClientActionManager.h"

NetworkClient::NetworkClient(const std::string &strServerIpAddress, const std::string &strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
{
}

NetworkClient::~NetworkClient()
{
}

bool NetworkClient::Start()
{
	if (m_bIsRunning)
	{
		LOG_ERROR(CLIENT_LOG_NETWORK_ALREADY_RUNNING);
		return false;
	}

	if (!BASE::Start())
	{
		LOG_ERROR(CLIENT_LOG_NETWORK_START_FAILED);
		return false;
	}

	LOG_INFO(CLIENT_LOG_NETWORK_STARTING);

	m_oSocket = common::CreateScope<networking::Socket>(m_strIpAddress, m_strPort);
	if (!m_oSocket->Open())
	{
		LOG_ERROR(CLIENT_LOG_NETWORK_SOCKET_OPEN_FAILED, m_strIpAddress, m_strPort);
		return false;
	}

	m_bIsRunning = true;

	LOG_INFO(CLIENT_LOG_NETWORK_STARTED, m_strIpAddress, m_strPort);

	return m_bIsRunning;
}


bool NetworkClient::ConnectToServer()
{
	if (!m_bIsRunning)
	{
		LOG_ERROR(CLIENT_LOG_CONNECT_NOT_RUNNING, m_strIpAddress, m_strPort);
		return false;
	}

	m_eConnectionStatus = ConnectionStatuses::Connecting;

	networking::ConnectToServerPacket oConnectToServerPacket;
	if(!SendPacket(oConnectToServerPacket))
	{
		LOG_ERROR(CLIENT_LOG_CONNECT_SEND_FAILED, m_strIpAddress, m_strPort);
		return false;
	}

	return true;
}

void NetworkClient::Update()
{
	ReceivePackets();
	ProcessPendingPackets();
	ProcessPackets();
}

ConnectionStatuses NetworkClient::GetConnectionStatus() const
{
	return m_eConnectionStatus;
}

void NetworkClient::SetConnectionStatus(const IN ConnectionStatuses eConnectionStatus)
{
	m_eConnectionStatus = eConnectionStatus;
}

bool NetworkClient::ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket)
{
	if (!ClientActionManager::GetInstance().Submit(oReceivedPacket))
		return false;

	return true;
}
