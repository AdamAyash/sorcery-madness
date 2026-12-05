#pragma once

#include "../Network/NetworkManager.h"
#include "GameWorld.h"
	 
class GameContext
{
public:
	GameContext();
	~GameContext();

public:
	NetworkManager m_oNetworkManager;
	GameWorld m_oGameWorld;
};