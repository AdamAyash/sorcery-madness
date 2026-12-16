#include "ServerWorld.h"

ServerWorld::ServerWorld()
{
}

ServerWorld::~ServerWorld()
{
}


void ServerWorld::AddPlayer(IN const uint32_t nSessionId)
{
	if(m_oPlayersMap.contains(nSessionId))
		return;

	gameShared::Player oPlayer;


	m_oPlayersMap[nSessionId] = oPlayer;