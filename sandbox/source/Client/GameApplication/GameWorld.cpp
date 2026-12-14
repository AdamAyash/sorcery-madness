#include "GameWorld.h"

GameWorld::GameWorld()
{
}

GameWorld::~GameWorld()
{
}

void GameWorld::ApplySnapshot(IN const std::vector<gameShared::Player>& oPlayers)
{
	m_oPlayers.clear();

	for (const auto& oPlayer : oPlayers)
		m_oPlayers[oPlayer.nSessionId] = oPlayer;
}

const std::unordered_map<uint32_t, gameShared::Player>& GameWorld::GetPlayers() const
{
	return m_oPlayers;
}
