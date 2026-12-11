#include "NetworkClient.h"
#include <Common/Common.h>
#include <Networking/Packets/Impementations/ConnectToServerPacket.h>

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
		LOG_ERROR("Network client is already running.");
		return false;
	}

	if (!BASE::Start())
	{
		LOG_ERROR("Failed to start.");
		return false;
	}

	LOG_INFO("Network client is starting...");

	m_oSocket = common::CreateScope<networking::Socket>(m_strIpAddress, m_strPort);
	if (!m_oSocket->Open())
	{
		LOG_ERROR("An error occurred while opening the NetworkClient socket");
		return false;
	}

	m_bIsRunning = true;

	LOG_INFO("Network client successfully started on {0}:{1}", m_strIpAddress, m_strPort);

	return m_bIsRunning;
}


bool NetworkClient::ConnectToServer()
{
	ASSERT(m_bIsRunning);

	m_eConnectionStatus = ConnectionStatuses::Connecting;

	networking::ConnectToServerPacket oConnectToServerPacket;
	if(!SendPacket(oConnectToServerPacket))
	{
		LOG_ERROR("Failed to send connect to server packet.");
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
	return true;
}
