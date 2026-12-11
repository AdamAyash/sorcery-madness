#include "NetworkManager.h"
#include "../Actions/ServerActionManager/ServerActionManager.h"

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
		LOG_ERROR("Failed to start.");
		return false;
	}

	LOG_INFO("Server is starting...");

	m_oSocket = common::CreateScope<networking::ServerSocket>(m_strIpAddress, m_strPort);
	if (!m_oSocket->Open())
	{
		LOG_ERROR("An error occurred while opening the server socket");
		return false;
	}

	LOG_INFO("Server successfully started on {0}:{1}", m_strIpAddress, m_strPort);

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
	{
		//TODO LOG
		return false;
	}

	return true;
}