#include "NetworkManager.h"
#include <Common/Common.h>
#include "../LogMessages/ClientLogMessages.h"
#include "../GameApplication/Actions/ClientActionManager/ClientActionManager.h"
#include <Networking/Packets/Impementations/ConnectPacket.h>
#include <Networking/Packets/Impementations/DisconnectPacket.h>

NetworkManager::NetworkManager(const std::string &strServerIpAddress, const std::string &strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
{
}

NetworkManager::~NetworkManager()
{
	Disconnect();
}

bool NetworkManager::Start()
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


bool NetworkManager::ConnectToServer()
{
	if (!m_bIsRunning)
	{
		LOG_ERROR(CLIENT_LOG_CONNECT_NOT_RUNNING, m_strIpAddress, m_strPort);
		return false;
	}

	m_eConnectionStatus = ConnectionStatuses::Connecting;

	networking::ConnectPacket oConnectPacket;
	if(!SendPacket(oConnectPacket))
	{
		LOG_ERROR(CLIENT_LOG_CONNECT_SEND_FAILED, m_strIpAddress, m_strPort);
		return false;
	}

	return true;
}

void NetworkManager::Update()
{
	ReceivePackets();
	ProcessPendingPackets();
	ProcessPackets();
}

ConnectionStatuses NetworkManager::GetConnectionStatus() const
{
	return m_eConnectionStatus;
}

void NetworkManager::SetConnectionStatus(const IN ConnectionStatuses eConnectionStatus)
{
	m_eConnectionStatus = eConnectionStatus;
}

bool NetworkManager::ProcessPacket(const IN networking::ReceivedPacket& oReceivedPacket)
{
	if (!ClientActionManager::GetInstance().Submit(oReceivedPacket))
		return false;

	return true;
}

void NetworkManager::Disconnect()
{
	networking::DisconnectPacket oDisconnectPacket;
	if (!SendPacket(oDisconnectPacket))
	{
		LOG_ERROR(CLIENT_LOG_CONNECT_SEND_FAILED, m_strIpAddress, m_strPort);
		return;
	}
}
