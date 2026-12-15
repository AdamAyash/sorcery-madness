#include "Server.h"
#include "Sessions/Session.h"
#include "LogMessages/ServerLogMessages.h"
#include <Networking/Packets/Impementations/WorldSimulationPacket.h>
#include <chrono>
#include <thread>

constexpr auto SERVER_TICK_RATE = std::chrono::duration_cast<common::Clock::duration>(std::chrono::duration<double>(1.0 / 60.0));
constexpr auto WORLD_STATE_RATE = std::chrono::duration_cast<common::Clock::duration>(std::chrono::duration<double>(1.0 / 10.0));

Server::Server()
{
}

Server::~Server()
{
}

void Server::Run()
{
	m_oNetworkManager = common::CreateScope<NetworkManager>("127.0.0.1", "3000");
	m_oServerContext = common::CreateScope<ServerContext>(*m_oNetworkManager);

	m_bIsRunning = m_oNetworkManager->Start();
	if (!m_bIsRunning)
	{
		LOG_ERROR(SERVER_LOG_START_FAILED);
		return;
	}

	auto previousTime = common::Clock::now();

	auto nextServerTick = previousTime;
	auto nextWorldStateUpdate = previousTime;

	while (m_bIsRunning)
	{
		const auto currentTime = common::Clock::now();

		if (currentTime >= nextServerTick)
		{
			Tick();
			nextServerTick += SERVER_TICK_RATE;
		}

		if (currentTime >= nextWorldStateUpdate)
		{
			Simulate();
			nextWorldStateUpdate += WORLD_STATE_RATE;
		}

		std::this_thread::sleep_until(
			std::min(nextServerTick, nextWorldStateUpdate));
	}
}

void Server::Tick()
{
	m_oNetworkManager->Update();
	m_oServerActionManager.Execute(*m_oServerContext, ActionCategory::System);
}

void Server::Simulate()
{
	m_oServerActionManager.Execute(*m_oServerContext, ActionCategory::Gameplay);

	networking::WorldSimulationPacket oServerSimulationPacket;
	oServerSimulationPacket.oPlayers = m_oServerContext->oServerWorld->m_oPlayers;

	for (const auto& player : m_oServerContext->oServerWorld->m_oPlayers)
	{
		const auto& oSession = m_oServerContext->oSessionManager->GetSession(player.nSessionId);

		if (!m_oNetworkManager->SendPacket(oServerSimulationPacket, &oSession.GetClientAddress()))
		{
			continue;
		}
	}
}
