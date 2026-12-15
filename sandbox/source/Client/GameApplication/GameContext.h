#pragma once

#include <Common/Common.h>
#include "../Network/NetworkClient.h"
#include "GameWorld.h"
	 
class GameContext
{
public:
	GameContext();
	~GameContext();

public:
	common::Scope<NetworkClient> pNetworkClient = nullptr;
	common::Scope<GameWorld> pGameWorld = common::CreateScope<GameWorld>();

	uint32_t nSessionId = 0;
};