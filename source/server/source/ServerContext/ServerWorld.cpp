#include "ServerWorld.h"
#include <Networking/NetworkingConfig.h>
#include <random>

ServerWorld::ServerWorld()
{
}

ServerWorld::~ServerWorld()
{
	m_oPlayersMap.clear();
}

bool ServerWorld::AddPlayer(IN const uint32_t nSessionId)
{
	std::vector<std::pair<float, float>> oSpawnPositions = { { 500, 500 }, { 300, 300 },{ 100, 100 },{ 400, 300 } };

	if (nSessionId <= 0)
		return false;

	if (m_oPlayersMap.size() > networking::n_MAX_PLAYER_SESSIONS_SUPPORTED)
		return false;

	if (m_oPlayersMap.contains(nSessionId))
		return false;

	std::random_device oRandomDevice;
	std::mt19937 oGenerator(oRandomDevice());

	std::uniform_int_distribution<size_t> oDistribution(
		0, oSpawnPositions.size() - 1
	);

	const auto oSpawnPosition = oSpawnPositions[oDistribution(oGenerator)];

	gameShared::Player oPlayer;
	oPlayer.fPositionX = oSpawnPosition.first;
	oPlayer.fPositionY = oSpawnPosition.second;
	oPlayer.nSessionId = nSessionId;

	m_oPlayersMap[nSessionId] = oPlayer;

	return true;
}

bool ServerWorld::RemovePlayer(IN const uint32_t nSessionId)
{
	if (nSessionId <= 0)
		return false;

	if (!m_oPlayersMap.contains(nSessionId))
		return false;

	m_oPlayersMap.erase(nSessionId);

	return true;
}

gameShared::Player& ServerWorld::GetPlayer(IN const uint32_t nSessionId)
{
	auto& oPlayer = m_oPlayersMap.at(nSessionId);
	return oPlayer;
}

const std::vector<gameShared::Player> ServerWorld::GetPlayers() const
{
	std::vector<gameShared::Player> oPlayers;

	for (const auto& oPlayerIterator : m_oPlayersMap)
		oPlayers.push_back(oPlayerIterator.second);

	return oPlayers;
}