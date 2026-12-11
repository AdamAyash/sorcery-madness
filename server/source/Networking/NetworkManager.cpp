#include "NetworkManager.h"
#include "../Actions/ServerActionManager/ServerActionManager.h"
#include "../LogMessages/ServerLogMessages.h"

NetworkManager::NetworkManager(const std::string& strServerIpAddress, const std::string& strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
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
	if (!ServerActionManager::GetInstance().Submit(oReceivedPacket))
		return false;	// NetworkEndpoint::ProcessPackets logs the failure with the packet details

	return true;
}