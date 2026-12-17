#include "ServerWorld.h"
#include <Networking/NetworkingConfig.h>

ServerWorld::ServerWorld()
{
}

ServerWorld::~ServerWorld()
{
	m_oPlayersMap.clear();
}

void ServerWorld::AddPlayer(IN const uint32_t nSessionId)
{
	if (m_oPlayersMap.size() > networking::n_MAX_PLAYER_SESSIONS_SUPPORTED)
		return;

	if (m_oPlayersMap.contains(nSessionId))
		return;

	gameShared::Player oPlayer;
	oPlayer.nSessionId = nSessionId;

	m_oPlayersMap[nSessionId] = oPlayer;
}

const std::vector<gameShared::Player> ServerWorld::GetPlayers() const
{
	std::vector<gameShared::Player> oPlayers;

	for (const auto oPlayerIterator : m_oPlayersMap)
		oPlayers.push_back(oPlayerIterator.second);

	return oPlayers;
}