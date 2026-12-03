#include "Server.h"
#include <Networking/Networking.h>
#include "Sessions/Session.h"
#include <chrono>

constexpr auto SERVER_TICK_RATE = std::chrono::duration<double>(1.0 / 60.0);
constexpr auto WORLD_STATE_RATE = std::chrono::duration_cast<common::Clock::duration>(std::chrono::duration<double>(1.0 / 10.0));

Server::Server(const std::string &strServerIpAddress, const std::string &strPort)
	: NetworkEndpoint(strServerIpAddress, strPort)
{
}

Server::~Server()
{
}

bool Server::Start()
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

	m_bIsRunning = true;

	LOG_INFO("Server successfully started on {0}:{1}", m_strIpAddress, m_strPort);

	return m_bIsRunning;
}

void Server::Run()
{
	auto previousTime = common::Clock::now();

	auto nextSimulationTick = previousTime;
	auto nextWorldStateUpdate = previousTime;

	while (m_bIsRunning)
	{
		const auto currentTime = common::Clock::now();

		ReceivePackets();
		ProcessPendingPackets();
		ProcessPackets();

		if (currentTime >= nextWorldStateUpdate)
		{
			Simulate();
			nextWorldStateUpdate += WORLD_STATE_RATE;
		}
	}
}

bool Server::ProcessPacket(const networking::ReceivedPacket &oReceivedPacket)
{
	return true;
}

void Server::Simulate()
{
}
