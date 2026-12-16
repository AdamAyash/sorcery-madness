#pragma once

#include <Common/Common.h>
#include "../Networking/NetworkManager.h"
#include "GameWorld.h"
	 
class GameContext
{
public:
	GameContext();
	~GameContext();

public:
	common::Scope<NetworkManager> pNetworkManager = nullptr;
	common::Scope<GameWorld> pGameWorld = common::CreateScope<GameWorld>();

	uint32_t nSessionId = 0;
};