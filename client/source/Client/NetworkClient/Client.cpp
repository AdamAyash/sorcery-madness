#include "Client.h"
#include <Common/Common.h>

Client::Client(const std::string &strServerIpAddress, const std::string &strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
{
}

Client::~Client()
{
}

bool Client::Start()
{
	if (!BASE::Start())
	{
		LOG_ERROR("Failed to start.");
		return false;
	}

	LOG_INFO("Client is starting...");

	m_oSocket = common::CreateScope<networking::Socket>(m_strIpAddress, m_strPort);
	if (!m_oSocket->Open())
	{
		LOG_ERROR("An error occurred while opening the client socket");
		return false;
	}

	m_bIsRunning = true;

	LOG_INFO("Client successfully started on {0}:{1}", m_strIpAddress, m_strPort);

	return m_bIsRunning;
}

void Client::Update()
{
	ReceivePackets();
	ProcessPendingPackets();
	ProcessPackets();
}

bool Client::ProcessPacket(const networking::ReceivedPacket &oReceivedPacket)
{
	return true;
}
